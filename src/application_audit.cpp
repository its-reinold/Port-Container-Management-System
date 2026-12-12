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

bool Application::auditRegistryNode(const NodeBST* node, std::ostream& output) const {
    bool valid = true;
    if (node != nullptr) {
        const int activeRelations = hitungKapalDariKontainer(daftarKapal_, node->info.nomorKontainer);
        std::string normalized;
        std::string reason;
        if (!validateContainerNumber(node->info.nomorKontainer, normalized, reason)) {
            output << "[ERROR] Key BST tidak valid: " << node->info.nomorKontainer << " — " << reason << "\n";
            valid = false;
        }
        if (kebutuhanTEU(node->info.ukuranKaki) == -1 || !isPositiveFinite(node->info.beratTon) || node->info.beratTon > MAX_CONTAINER_WEIGHT_TON ||
            trimText(node->info.pemilik).empty()) {
            output << "[ERROR] Metadata fisik/identitas BST tidak valid untuk " << node->info.nomorKontainer << ".\n";
            valid = false;
        }
        switch (node->info.status) {
            case StatusKontainer::TERDAFTAR:
            case StatusKontainer::DIMUAT:
            case StatusKontainer::DIBONGKAR:
                break;
            default:
                output << "[ERROR] Nilai enum status kontainer tidak dikenali untuk "
                       << node->info.nomorKontainer << ".\n";
                valid = false;
                break;
        }
        if (node->info.status == StatusKontainer::TERDAFTAR && !node->info.kodeKapal.empty()) {
            output << "[ERROR] Kontainer TERDAFTAR tidak boleh memiliki kodeKapal aktif/terakhir.\n";
            valid = false;
        }
        if (node->info.status == StatusKontainer::DIMUAT && node->info.kodeKapal.empty()) {
            output << "[ERROR] Kontainer DIMUAT harus memiliki kodeKapal aktif.\n";
            valid = false;
        }
        if (node->info.status == StatusKontainer::DIBONGKAR && node->info.kodeKapal.empty()) {
            output << "[ERROR] Kontainer DIBONGKAR harus menyimpan kode kapal terakhir.\n";
            valid = false;
        }
        if (node->info.status == StatusKontainer::DIMUAT) {
            const ElmKapal* ship = findKapal(daftarKapal_, node->info.kodeKapal);
            const ElmKontainer* child = findKontainer(ship, node->info.nomorKontainer);
            if (activeRelations != 1 || ship == nullptr || child == nullptr || !sameContainerData(child->info, node->info)) {
                output << "[ERROR] BST " << node->info.nomorKontainer << " berstatus DIMUAT tetapi relasi MLL tidak tepat satu/sinkron.\n";
                valid = false;
            }
        } else if (activeRelations != 0) {
            output << "[ERROR] BST " << node->info.nomorKontainer << " berstatus "
                   << statusToString(node->info.status) << " tetapi masih mempunyai Child aktif.\n";
            valid = false;
        }

        const bool leftValid = auditRegistryNode(node->left, output);
        const bool rightValid = auditRegistryNode(node->right, output);
        valid = valid && leftValid && rightValid;
    }
    return valid;
}

bool Application::runIntegrityAudit(std::ostream& output) const {
    if (mllHasParentCycle(daftarKapal_)) {
        output << "[ERROR] Siklus pointer terdeteksi pada daftar Parent MLL-00. Audit dihentikan.\n";
        return false;
    }

    const ElmKapal* cycleCheckShip = daftarKapal_.first;
    while (cycleCheckShip != nullptr) {
        if (mllHasChildCycle(cycleCheckShip)) {
            output << "[ERROR] Siklus pointer Child terdeteksi pada kapal "
                   << cycleCheckShip->info.kodeKapal << ". Audit dihentikan.\n";
            return false;
        }
        cycleCheckShip = cycleCheckShip->next;
    }

    bool valid = true;
    const ElmKapal* ship = daftarKapal_.first;
    const ElmKapal* finalShip = nullptr;
    int totalChildren = 0;

    while (ship != nullptr) {
        finalShip = ship;
        if (ship->ownerList != &daftarKapal_) {
            output << "[ERROR] Parent " << ship->info.kodeKapal
                   << " memiliki ownerList yang tidak sesuai.\n";
            valid = false;
        }
        int calculatedTEU = 0;
        double calculatedWeight = 0.0;
        const ElmKontainer* child = ship->firstKontainer;
        while (child != nullptr) {
            ++totalChildren;
            if (child->ownerShip != ship) {
                output << "[ERROR] Child " << child->info.nomorKontainer
                       << " memiliki ownerShip yang tidak sesuai dengan Parent.\n";
                valid = false;
            }
            const int teu = kebutuhanTEU(child->info.ukuranKaki);
            if (teu == -1 || !isPositiveFinite(child->info.beratTon) ||
                child->info.beratTon > MAX_CONTAINER_WEIGHT_TON) {
                output << "[ERROR] Data fisik Child tidak valid pada " << child->info.nomorKontainer << ".\n";
                valid = false;
            } else {
                calculatedTEU += teu;
                calculatedWeight += child->info.beratTon;
                if (!std::isfinite(calculatedWeight)) {
                    output << "[ERROR] Akumulasi berat Child tidak finite pada kapal "
                           << ship->info.kodeKapal << ".\n";
                    valid = false;
                }
            }

            std::string normalized;
            std::string reason;
            if (!validateContainerNumber(child->info.nomorKontainer, normalized, reason)) {
                output << "[ERROR] Nomor Child tidak valid: " << child->info.nomorKontainer << " — " << reason << "\n";
                valid = false;
            }
            const NodeBST* record = findNodeBST(rootBST_, child->info.nomorKontainer);
            if (record == nullptr || record->info.status != StatusKontainer::DIMUAT ||
                record->info.kodeKapal != ship->info.kodeKapal || !sameContainerData(child->info, record->info)) {
                output << "[ERROR] Child " << child->info.nomorKontainer << " tidak sinkron dengan BST/Parent.\n";
                valid = false;
            }
            if (hitungKapalDariKontainer(daftarKapal_, child->info.nomorKontainer) != 1) {
                output << "[ERROR] Child " << child->info.nomorKontainer << " tidak memiliki kardinalitas MLL-00 tepat satu.\n";
                valid = false;
            }
            child = child->next;
        }

        if (calculatedTEU != ship->info.teuTerpakai ||
            !std::isfinite(ship->info.totalBeratTon) ||
            ship->info.totalBeratTon < 0.0 ||
            !std::isfinite(calculatedWeight) ||
            !relativeWeightEqual(calculatedWeight, ship->info.totalBeratTon)) {
            output << "[ERROR] Agregat kapal " << ship->info.kodeKapal
                   << " tidak cocok dengan hasil traversal Child.\n";
            valid = false;
        }
        if (ship->info.kapasitasTEU <= 0 || calculatedTEU > ship->info.kapasitasTEU) {
            output << "[ERROR] Kapasitas/TEU kapal " << ship->info.kodeKapal << " tidak valid.\n";
            valid = false;
        }

        const ElmKapal* duplicateCheck = ship->next;
        while (duplicateCheck != nullptr) {
            if (duplicateCheck->info.kodeKapal == ship->info.kodeKapal) {
                output << "[ERROR] Kode Parent duplikat: " << ship->info.kodeKapal << ".\n";
                valid = false;
            }
            duplicateCheck = duplicateCheck->next;
        }
        ship = ship->next;
    }

    if (finalShip != daftarKapal_.last) {
        output << "[ERROR] Pointer last ListKapal tidak menunjuk Parent terakhir.\n";
        valid = false;
    }
    if ((daftarKapal_.first == nullptr) != (daftarKapal_.last == nullptr)) {
        output << "[ERROR] first/last ListKapal tidak konsisten untuk kondisi kosong.\n";
        valid = false;
    }
    if (daftarKapal_.last != nullptr && daftarKapal_.last->next != nullptr) {
        output << "[ERROR] Pointer next pada Parent terakhir harus NULL.\n";
        valid = false;
    }
    if (totalChildren != hitungSeluruhKontainerAktif(daftarKapal_)) {
        output << "[ERROR] Perhitungan jumlah Child aktif tidak konsisten.\n";
        valid = false;
    }
    if (totalChildren != countDimuatBST(rootBST_)) {
        output << "[ERROR] Jumlah Child aktif tidak sama dengan jumlah node BST berstatus DIMUAT.\n";
        valid = false;
    }
    if (!validasiUrutanBST(rootBST_, nullptr, nullptr)) {
        output << "[ERROR] Invariant urutan key BST dilanggar.\n";
        valid = false;
    }
    if (!auditRegistryNode(rootBST_, output)) {
        valid = false;
    }

    if (valid) {
        output << "[OK] Parent kapal dan pointer first/last konsisten.\n";
        output << "[OK] TEU dan totalBeratTon sesuai hasil hitung Child.\n";
        output << "[OK] Setiap Child mempunyai tepat satu relasi aktif dan metadata BST cocok.\n";
        output << "[OK] Status TERDAFTAR/DIBONGKAR tidak memiliki Child aktif.\n";
        output << "[OK] Aturan urutan BST valid dan tidak ditemukan key duplikat.\n";
    }
    return valid;
}

bool Application::loadDemoData(std::ostream& output) {
    bool success = daftarKapal_.first == nullptr && rootBST_ == nullptr;
    if (!success) {
        output << "Data demo hanya dapat dimuat saat struktur masih kosong.\n";
    } else {
        const InfoKapal ships[3] = {
            {"KPL-001", "Kapal Contoh A", "Indonesia", 12, 0, 0.0},
            {"KPL-002", "Kapal Contoh B", "Singapore", 10, 0, 0.0},
            {"KPL-003", "Kapal Contoh C", "Indonesia", 10, 0, 0.0}
        };
        for (int index = 0; index < 3; ++index) {
            ElmKapal* ship = createElmKapal(ships[index]);
            if (ship == nullptr || !insertLastKapal(daftarKapal_, ship)) {
                delete ship;
                success = false;
            }
        }

        const InfoBST containers[6] = {
            {"MSKU1234565", 20, 12.5, "PT Samudra", StatusKontainer::TERDAFTAR, ""},
            {"CMAU1122332", 40, 18.0, "PT Nusantara", StatusKontainer::TERDAFTAR, ""},
            {"TGHU7654320", 20, 9.5, "PT Samudra", StatusKontainer::TERDAFTAR, ""},
            {"TCKU4455668", 40, 20.0, "PT Samudra", StatusKontainer::TERDAFTAR, ""},
            {"TEMU9988772", 20, 8.0, "PT Nusantara", StatusKontainer::TERDAFTAR, ""},
            {"TLLU2233440", 40, 14.0, "PT Nusantara", StatusKontainer::TERDAFTAR, ""}
        };
        for (int index = 0; index < 6; ++index) {
            std::string normalized;
            std::string reason;
            if (!validateContainerNumber(containers[index].nomorKontainer, normalized, reason) ||
                !insertNodeBST(rootBST_, containers[index])) {
                success = false;
                output << "Gagal memuat data demo kontainer " << containers[index].nomorKontainer << ".\n";
            }
        }

        if (success) {
            std::string message;
            success = loadContainerInternal("KPL-001", "MSKU1234565", "Peralatan elektronik", message);
            success = loadContainerInternal("KPL-001", "CMAU1122332", "Bahan bangunan", message) && success;
            success = loadContainerInternal("KPL-002", "TGHU7654320", "Kebutuhan rumah tangga", message) && success;
            success = loadContainerInternal("KPL-002", "TEMU9988772", "Produk kemasan", message) && success;
            success = loadContainerInternal("KPL-003", "TCKU4455668", "Mesin industri", message) && success;
            success = loadContainerInternal("KPL-003", "TLLU2233440", "Komponen mesin", message) && success;
        }

        if (!success) {
            clearListKapal(daftarKapal_);
            clearBST(rootBST_);
            output << "Data demo dibatalkan dan seluruh struktur dibersihkan agar tidak tersisa data parsial.\n";
        } else {
            output << "Data demo berhasil dimuat: 3 Parent, 6 node BST, 6 Child aktif.\n";
            output << "Validasi awal: semua nomor kontainer demo lolos format dan check digit.\n";
        }
    }
    return success;
}
