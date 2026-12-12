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

void Application::transshipment(bool& running) {
    if (mllHasParentCycle(daftarKapal_)) {
        std::cout << "Transshipment dibatalkan: siklus pointer Parent MLL terdeteksi; audit diperlukan.\n";
        return;
    }

    const ElmKapal* cycleCheckShip = daftarKapal_.first;
    while (cycleCheckShip != nullptr) {
        if (mllHasChildCycle(cycleCheckShip)) {
            std::cout << "Transshipment dibatalkan: siklus pointer Child terdeteksi pada kapal "
                      << cycleCheckShip->info.kodeKapal << "; audit diperlukan.\n";
            return;
        }
        cycleCheckShip = cycleCheckShip->next;
    }

    std::string sourceCode;
    std::string destinationCode;
    std::string rawNumber;
    if (!readRequiredText("Kode kapal asal: ", sourceCode, 24U) ||
        !readRequiredText("Kode kapal tujuan: ", destinationCode, 24U) ||
        !readRequiredText("Nomor kontainer: ", rawNumber, 32U)) {
        running = false;
    } else {
        sourceCode = toUpperAscii(sourceCode);
        destinationCode = toUpperAscii(destinationCode);
        std::string number;
        std::string reason;
        if (!validateContainerNumber(rawNumber, number, reason)) {
            std::cout << "Transshipment ditolak: " << reason << "\n";
        } else if (sourceCode == destinationCode) {
            std::cout << "Transshipment ditolak: kapal asal dan tujuan harus berbeda.\n";
        } else {
            ElmKapal* source = findKapal(daftarKapal_, sourceCode);
            ElmKapal* destination = findKapal(daftarKapal_, destinationCode);
            NodeBST* record = findNodeBST(rootBST_, number);
            bool valid = true;
            std::string message;
            if (source == nullptr || destination == nullptr || record == nullptr) {
                valid = false;
                message = "Kapal asal/tujuan atau kontainer tidak ditemukan.";
            } else if (record->info.status != StatusKontainer::DIMUAT || record->info.kodeKapal != sourceCode) {
                valid = false;
                message = "Kontainer tidak tercatat DIMUAT pada kapal asal.";
            } else if (findKontainer(source, number) == nullptr || hitungKapalDariKontainer(daftarKapal_, number) != 1 ||
                       !sameContainerData(findKontainer(source, number)->info, record->info)) {
                valid = false;
                message = "Relasi MLL atau metadata Child/BST tidak konsisten; transaksi dibatalkan.";
            } else {
                const int required = kebutuhanTEU(record->info.ukuranKaki);
                const ElmKontainer* movingChild = findKontainer(source, number);
                if (!shipChildrenMatchAggregates(*source)) {
                    valid = false;
                    message = "Agregat TEU/berat kapal asal tidak sinkron dengan seluruh Child; transshipment dibatalkan.";
                } else if (!shipChildrenMatchAggregates(*destination)) {
                    valid = false;
                    message = "Agregat TEU/berat kapal tujuan tidak sinkron dengan seluruh Child; transshipment dibatalkan.";
                } else if (required < 1 || !isPositiveFinite(record->info.beratTon) ||
                           record->info.beratTon > MAX_CONTAINER_WEIGHT_TON ||
                           source->info.teuTerpakai < required) {
                    valid = false;
                    message = "Data kontainer atau agregat TEU kapal asal tidak valid; transshipment dibatalkan.";
                } else if (destination->info.teuTerpakai > destination->info.kapasitasTEU - required) {
                    valid = false;
                    message = "Kapasitas kapal tujuan tidak mencukupi.";
                } else if (movingChild == nullptr ||
                           static_cast<double>(destination->info.totalBeratTon) + movingChild->info.beratTon >
                               static_cast<double>(std::numeric_limits<double>::max())) {
                    valid = false;
                    message = "Agregat berat kapal tujuan tidak valid; transshipment dibatalkan.";
                }
            }

            if (valid) {
                ElmKontainer* moved = detachKontainer(source, number);
                if (moved == nullptr) {
                    valid = false;
                    message = "Pelepasan dari kapal asal gagal; data tidak diubah.";
                } else {
                    const int required = kebutuhanTEU(moved->info.ukuranKaki);
                    source->info.teuTerpakai -= required;
                    source->info.totalBeratTon -= moved->info.beratTon;
                    if (source->info.totalBeratTon < 0.0 &&
                        source->info.totalBeratTon > -WEIGHT_ROUNDING_TOLERANCE_TON) {
                        source->info.totalBeratTon = 0.0;
                    }
                    if (insertFirstKontainer(daftarKapal_, destination, moved)) {
                        destination->info.teuTerpakai += required;
                        destination->info.totalBeratTon += moved->info.beratTon;
                        record->info.kodeKapal = destinationCode;
                        message = "Transshipment berhasil. Status tetap DIMUAT; Child berpindah ke kapal tujuan.";
                    } else {
                        insertFirstKontainer(daftarKapal_, source, moved);
                        source->info.teuTerpakai += required;
                        source->info.totalBeratTon += moved->info.beratTon;
                        valid = false;
                        message = "Insert pada kapal tujuan gagal; Child dikembalikan ke kapal asal.";
                    }
                }
            }
            std::cout << message << "\n";
        }
    }
}
