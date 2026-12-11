#include "application.hpp"
#include "application_internal.hpp"

#include "bst.hpp"
#include "input.hpp"
#include "mll.hpp"
#include "validation.hpp"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <new>
#include <ostream>
#include <string>

using namespace app_detail;

void Application::addShip(bool& running) {
    std::string rawCode;
    std::string name;
    std::string country;
    int capacity = 0;
    if (!readRequiredText("Kode kapal unik: ", rawCode, 24U) ||
        !readRequiredText("Nama kapal: ", name, 80U) ||
        !readRequiredText("Negara asal kapal: ", country, 80U) ||
        !readIntInRange("Kapasitas maksimum (TEU, >0): ", 1, 1000000, capacity)) {
        running = false;
        return;
    }

    std::string code;
    std::string reason;
    if (!validateShipCode(rawCode, code, reason)) {
        std::cout << "Penambahan kapal ditolak: " << reason << "\n";
    } else if (shipCount() >= MAX_SHIP_RECORDS) {
        std::cout << "Batas simulasi tercapai: maksimal " << MAX_SHIP_RECORDS << " kapal.\n";
    } else if (findKapal(daftarKapal_, code) != nullptr) {
        std::cout << "Ditolak: kode kapal sudah terdaftar.\n";
    } else {
        InfoKapal info{code, name, country, capacity, 0, 0.0F};
        ElmKapal* node = createElmKapal(info);
        if (node == nullptr) {
            std::cout << "Gagal alokasi Parent. Data tidak berubah.\n";
        } else if (insertLastKapal(daftarKapal_, node)) {
            std::cout << "Kapal berhasil ditambahkan pada akhir list Parent.\n";
        } else {
            delete node;
            std::cout << "Insert Parent gagal. Data tidak berubah.\n";
        }
    }
}

void Application::deleteShip(bool& running) {
    std::string code;
    bool confirmed = false;
    if (!readRequiredText("Kode kapal yang akan dihapus: ", code, 24U)) {
        running = false;
    } else {
        code = toUpperAscii(code);
        ElmKapal* target = findKapal(daftarKapal_, code);
        if (target == nullptr) {
            std::cout << "Kapal tidak ditemukan.\n";
        } else if (!readYesNo("Hapus Parent dan lakukan auto-unload seluruh Child? [Y/T]: ", confirmed)) {
            running = false;
        } else if (confirmed) {
            bool valid = true;
            ElmKontainer* child = target->firstKontainer;
            while (child != nullptr && valid) {
                NodeBST* record = findNodeBST(rootBST_, child->info.nomorKontainer);
                if (record == nullptr || record->info.status != StatusKontainer::DIMUAT ||
                    record->info.kodeKapal != code || !sameContainerData(child->info, record->info) ||
                    hitungKapalDariKontainer(daftarKapal_, child->info.nomorKontainer) != 1) {
                    valid = false;
                    std::cout << "Auto-unload dibatalkan: ada Child yang tidak sinkron dengan BST.\n";
                }
                child = child->next;
            }

            if (valid) {
                child = target->firstKontainer;
                while (child != nullptr) {
                    NodeBST* record = findNodeBST(rootBST_, child->info.nomorKontainer);
                    if (record != nullptr) {
                        record->info.status = StatusKontainer::DIBONGKAR;
                    }
                    ElmKontainer* nextChild = child->next;
                    delete child;
                    child = nextChild;
                }
                target->firstKontainer = nullptr;
                target->info.teuTerpakai = 0;
                target->info.totalBeratTon = 0.0;

                ElmKapal* previous = nullptr;
                ElmKapal* current = daftarKapal_.first;
                bool found = false;
                while (current != nullptr && !found) {
                    if (current == target) {
                        found = true;
                    } else {
                        previous = current;
                        current = current->next;
                    }
                }
                if (found) {
                    if (previous == nullptr) {
                        daftarKapal_.first = target->next;
                    } else {
                        previous->next = target->next;
                    }
                    if (daftarKapal_.last == target) {
                        daftarKapal_.last = previous;
                    }
                    delete target;
                    std::cout << "Kapal dihapus. Metadata BST dipertahankan dengan status DIBONGKAR.\n";
                } else {
                    std::cout << "Parent tidak ditemukan saat unlink. Audit struktur disarankan.\n";
                }
            }
        } else {
            std::cout << "Penghapusan kapal dibatalkan pengguna.\n";
        }
    }
}

void Application::showShips() const {
    tampilkanKapalDanKontainer(daftarKapal_);
}

void Application::showMLLStatistics() const {
    int ships = 0;
    int activeContainers = 0;
    int activeTEU = 0;
    double activeWeight = 0.0;
    const ElmKapal* ship = daftarKapal_.first;
    while (ship != nullptr) {
        ++ships;
        activeContainers += hitungKontainerDariKapal(ship);
        activeTEU += ship->info.teuTerpakai;
        activeWeight += ship->info.totalBeratTon;
        ship = ship->next;
    }
    std::cout << "\nSTATISTIK MLL-00\n";
    std::cout << "Jumlah Parent/kapal       : " << ships << "\n";
    std::cout << "Jumlah Child aktif        : " << activeContainers << "\n";
    std::cout << "Total TEU terpakai        : " << activeTEU << "\n";
    std::cout << "Total berat aktif         : " << std::fixed << std::setprecision(2) << activeWeight << " ton\n";
    std::cout << "Jumlah node registri BST  : " << jumlahNodeBST(rootBST_) << "\n";
}
