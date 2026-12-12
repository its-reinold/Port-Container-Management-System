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
#include <sstream>

using namespace app_detail;

namespace {

bool hampirSamaUntukLaporan(double left, double right) {
    const double leftMagnitude = std::fabs(left);
    const double rightMagnitude = std::fabs(right);
    const double scale = (leftMagnitude > rightMagnitude) ? leftMagnitude : rightMagnitude;
    constexpr double RELATIVE_EPSILON = 1e-12;
    return std::fabs(left - right) <= RELATIVE_EPSILON * scale;
}

std::string formatBeratLaporan(double weight) {
    std::ostringstream formatted;
    formatted << std::setprecision(12) << std::defaultfloat << weight;
    return formatted.str();
}

} // namespace

void Application::showRequiredReports() const {
    printLine();
    std::cout << "LAPORAN 1 — KAPAL DENGAN TOTAL BERAT MUATAN AKTIF TERBESAR\n";
    const ElmKapal* ship = daftarKapal_.first;
    bool hasShip = false;
    double maximumWeight = 0.0;
    while (ship != nullptr) {
        if (!hasShip || ship->info.totalBeratTon > maximumWeight) {
            maximumWeight = ship->info.totalBeratTon;
            hasShip = true;
        }
        ship = ship->next;
    }
    if (!hasShip) {
        std::cout << "Belum ada kapal.\n";
    } else if (maximumWeight <= 0.0) {
        std::cout << "Belum ada muatan aktif pada kapal yang terdaftar.\n";
    } else {
        ship = daftarKapal_.first;
        while (ship != nullptr) {
            if (hampirSamaUntukLaporan(ship->info.totalBeratTon, maximumWeight)) {
                std::cout << "- " << ship->info.kodeKapal << " | " << ship->info.nama
                          << " | " << formatBeratLaporan(ship->info.totalBeratTon) << " ton\n";
            }
            ship = ship->next;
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
                      << " | Berat aktif: " << std::fixed << std::setprecision(2)
                      << current->totalBeratTon << " ton\n";
            current = current->next;
        }
    }
    clearListNegara(countryList);
    printLine();
}
