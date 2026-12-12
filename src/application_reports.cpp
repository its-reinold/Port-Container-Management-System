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

void Application::showRequiredReports() const {
    printLine();
    std::cout << "LAPORAN 1 — KAPAL DENGAN TOTAL BERAT MUATAN AKTIF TERBESAR\n";
    const ElmKapal* ship = daftarKapal_.first;
    bool hasShip = false;
    bool hasValidWeight = false;
    bool hasInvalidWeight = false;
    double maximumWeight = 0.0;
    while (ship != nullptr) {
        hasShip = true;
        if (!std::isfinite(ship->info.totalBeratTon) || ship->info.totalBeratTon < 0.0) {
            hasInvalidWeight = true;
        } else if (!hasValidWeight || ship->info.totalBeratTon > maximumWeight) {
            maximumWeight = ship->info.totalBeratTon;
            hasValidWeight = true;
        }
        ship = ship->next;
    }
    if (!hasShip) {
        std::cout << "Belum ada kapal.\n";
    } else if (!hasValidWeight) {
        std::cout << "Tidak ada agregat berat kapal yang valid untuk dilaporkan.\n";
    } else if (maximumWeight <= 0.0) {
        std::cout << "Belum ada muatan aktif pada kapal yang terdaftar.\n";
    } else {
        ship = daftarKapal_.first;
        while (ship != nullptr) {
            if (std::isfinite(ship->info.totalBeratTon) &&
                relativeWeightEqual(ship->info.totalBeratTon, maximumWeight)) {
                std::cout << "- " << ship->info.kodeKapal << " | " << ship->info.nama
                          << " | " << formatBeratTon(ship->info.totalBeratTon) << " ton\n";
            }
            ship = ship->next;
        }
    }
    if (hasInvalidWeight) {
        std::cout << "PERINGATAN: satu atau lebih kapal memiliki agregat berat non-finite/negatif; "
                     "data tersebut dikeluarkan dari peringkat. Jalankan audit integritas.\n";
    }

    std::cout << "\nLAPORAN 2 — PEMILIK DENGAN JUMLAH KONTAINER TERDAFTAR TERBANYAK\n";
    ListPemilik ownerList{nullptr};
    const bool success = akumulasiPemilikBST(rootBST_, ownerList);
    if (!success) {
        std::cout << "Laporan tidak lengkap: alokasi memori list bantu gagal.\n";
    } else if (ownerList.first == nullptr) {
        std::cout << "Belum ada kontainer terdaftar.\n";
    } else {
        int maximum = 0;
        ElmPemilik* current = ownerList.first;
        while (current != nullptr) {
            if (current->jumlah > maximum) {
                maximum = current->jumlah;
            }
            current = current->next;
        }
        current = ownerList.first;
        while (current != nullptr) {
            if (current->jumlah == maximum) {
                std::cout << "- " << current->namaPemilik << " | " << current->jumlah << " kontainer\n";
            }
            current = current->next;
        }
    }
    clearListPemilik(ownerList);
    std::cout << "Catatan: laporan pemilik menghitung seluruh registri BST, termasuk TERDAFTAR dan DIBONGKAR.\n";
    printLine();
}

void Application::countryRecap() const {
    ListNegara countryList{nullptr};
    const ElmKapal* ship = daftarKapal_.first;
    bool success = true;
    while (ship != nullptr && success) {
        success = tambahAtauAkumulasiNegara(countryList, ship->info.negaraAsal,
                                            ship->info.totalBeratTon);
        ship = ship->next;
    }

    printLine();
    std::cout << "REKAP BERAT MUATAN AKTIF PER NEGARA ASAL KAPAL\n";
    if (!success) {
        std::cout << "Rekap tidak lengkap: alokasi memori gagal.\n";
    } else if (countryList.first == nullptr) {
        std::cout << "Belum ada data kapal.\n";
    } else {
        const ElmNegara* current = countryList.first;
        while (current != nullptr) {
            std::cout << "- " << current->negara << " | Kapal: " << current->jumlahKapal
                      << " | Berat aktif: " << formatBeratTon(current->totalBeratTon)
                      << " ton\n";
            current = current->next;
        }
    }
    clearListNegara(countryList);
    printLine();
}
