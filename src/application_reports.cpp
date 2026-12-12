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

    const bool ownershipValid = mllVerifyAllOwnership(daftarKapal_);
    bool hasShip = false;
    bool hasValidShip = false;
    double maximumWeight = 0.0;

    if (!ownershipValid) {
        std::cout << "PERINGATAN: struktur MLL gagal preflight ownership; peringkat kapal tidak dihitung.\n";
    } else {
        const ElmKapal* ship = daftarKapal_.first;
        while (ship != nullptr) {
            hasShip = true;
            if (!shipChildrenMatchAggregates(*ship)) {
                std::cout << "PERINGATAN: kapal " << ship->info.kodeKapal
                          << " dikecualikan dari peringkat karena agregat TEU/berat tidak cocok dengan traversal Child.\n";
            } else if (!hasValidShip || ship->info.totalBeratTon > maximumWeight) {
                maximumWeight = ship->info.totalBeratTon;
                hasValidShip = true;
            }
            ship = ship->next;
        }

        if (!hasShip) {
            std::cout << "Belum ada kapal.\n";
        } else if (!hasValidShip) {
            std::cout << "Tidak ada kapal yang lolos validasi ownership dan agregat untuk dilaporkan.\n";
        } else if (maximumWeight <= 0.0) {
            std::cout << "Belum ada muatan aktif pada kapal yang lolos validasi.\n";
        } else {
            ship = daftarKapal_.first;
            while (ship != nullptr) {
                if (shipChildrenMatchAggregates(*ship) &&
                    relativeWeightEqual(ship->info.totalBeratTon, maximumWeight)) {
                    std::cout << "- " << ship->info.kodeKapal << " | " << ship->info.nama
                              << " | " << formatBeratTon(ship->info.totalBeratTon) << " ton\n";
                }
                ship = ship->next;
            }
        }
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
    std::cout << "\nREKAP BERAT MUATAN AKTIF PER NEGARA ASAL KAPAL\n";

    if (!mllVerifyAllOwnership(daftarKapal_)) {
        std::cout << "PERINGATAN: struktur MLL gagal preflight ownership; rekap negara tidak dihitung.\n";
        clearListNegara(countryList);
        printLine();
        return;
    }

    bool success = true;
    const ElmKapal* ship = daftarKapal_.first;
    while (ship != nullptr && success) {
        if (!shipChildrenMatchAggregates(*ship)) {
            std::cout << "PERINGATAN: kapal " << ship->info.kodeKapal
                      << " dikecualikan dari rekap negara karena agregat TEU/berat tidak cocok dengan traversal Child.\n";
        } else {
            success = tambahAtauAkumulasiNegara(countryList, ship->info.negaraAsal,
                                                ship->info.totalBeratTon);
        }
        ship = ship->next;
    }

    if (!success) {
        std::cout << "Rekap tidak lengkap: alokasi memori gagal.\n";
    } else if (countryList.first == nullptr) {
        std::cout << "Belum ada kapal yang lolos validasi agregat untuk direkap.\n";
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
