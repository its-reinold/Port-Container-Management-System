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
    } else if (bstReferencesShipCode(rootBST_, code)) {
        std::cout << "Ditolak: kode kapal masih dirujuk oleh riwayat kontainer pada BST (kapal aktif/terakhir).\n";
    } else {
        InfoKapal info{code, name, country, capacity, 0, 0.0};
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
    if (!mllVerifyAllOwnership(daftarKapal_)) {
        std::cout << "Penghapusan kapal dibatalkan: preflight integritas ownership MLL gagal "
                     "(kepemilikan, link Parent/Child, atau siklus pointer). Jalankan audit terlebih dahulu.\n";
        return;
    }

    std::string code;
    bool confirmed = false;
    if (!readRequiredText("Kode kapal yang akan dihapus: ", code, 24U)) {
        running = false;
        return;
    }

    code = toUpperAscii(code);
    ElmKapal* target = findKapal(daftarKapal_, code);
    if (target == nullptr) {
        std::cout << "Kapal tidak ditemukan.\n";
    } else if (!readYesNo("Hapus Parent dan lakukan auto-unload seluruh Child? [Y/T]: ", confirmed)) {
        running = false;
    } else if (!confirmed) {
        std::cout << "Penghapusan kapal dibatalkan pengguna.\n";
    } else {
        bool valid = target->ownerList == &daftarKapal_ &&
                     shipChildrenMatchAggregates(*target);
        if (!valid) {
            std::cout << "Auto-unload dibatalkan: ownership Child atau agregat TEU/berat "
                         "tidak cocok dengan hasil traversal. Audit diperlukan.\n";
        }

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
                if (record != nullptr) record->info.status = StatusKontainer::DIBONGKAR;
                ElmKontainer* nextChild = child->next;
                child->ownerShip = nullptr;
                delete child;
                child = nextChild;
            }
            target->firstKontainer = nullptr;
            target->info.teuTerpakai = 0;
            target->info.totalBeratTon = 0.0;

            if (deleteKapal(daftarKapal_, code)) {
                std::cout << "Kapal dihapus. Metadata BST dipertahankan dengan status DIBONGKAR.\n";
            } else {
                std::cout << "Kapal tidak dapat dihapus dari MLL. Periksa apakah Parent masih memiliki Child.\n";
            }
        }
    }
}

void Application::showShips() const {
    tampilkanKapalDanKontainer(daftarKapal_);
}

void Application::showMLLStatistics() const {
    std::cout << "\nSTATISTIK MLL-00\n";
    if (!mllVerifyAllOwnership(daftarKapal_)) {
        std::cout << "PERINGATAN: struktur MLL gagal preflight ownership; statistik Parent/Child/TEU/berat tidak dihitung.\n";
        std::cout << "Jumlah node registri BST  : " << jumlahNodeBST(rootBST_) << "\n";
        return;
    }

    int ships = 0;
    int validShips = 0;
    int excludedShips = 0;
    int activeContainers = 0;
    int activeTEU = 0;
    double activeWeight = 0.0;
    const ElmKapal* ship = daftarKapal_.first;
    while (ship != nullptr) {
        ++ships;
        if (!shipChildrenMatchAggregates(*ship)) {
            ++excludedShips;
            std::cout << "PERINGATAN: kapal " << ship->info.kodeKapal
                      << " dikecualikan dari statistik karena agregat TEU/berat tidak cocok dengan traversal Child.\n";
        } else {
            ++validShips;
            activeContainers += hitungKontainerDariKapal(ship);
            activeTEU += ship->info.teuTerpakai;
            activeWeight += ship->info.totalBeratTon;
        }
        ship = ship->next;
    }

    std::cout << "Jumlah Parent/kapal       : " << ships << "\n";
    std::cout << "Kapal lolos validasi      : " << validShips << "\n";
    std::cout << "Kapal dikecualikan        : " << excludedShips << "\n";
    std::cout << "Jumlah Child aktif valid  : " << activeContainers << "\n";
    std::cout << "Total TEU terpakai valid  : " << activeTEU << "\n";
    std::cout << "Total berat aktif valid   : " << formatBeratTon(activeWeight) << " ton\n";
    std::cout << "Jumlah node registri BST  : " << jumlahNodeBST(rootBST_) << "\n";
}
