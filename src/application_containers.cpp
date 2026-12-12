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

void Application::registerContainer(bool& running) {
    std::string rawNumber;
    if (!readRequiredText("Nomor kontainer 11 karakter: ", rawNumber, 32U)) {
        running = false;
        return;
    }

    std::string number;
    std::string reason;
    if (!validateContainerNumber(rawNumber, number, reason)) {
        std::cout << "Registrasi ditolak: " << reason << "\n";
        return;
    }

    int size = 0;
    bool validSize = false;
    while (running && !validSize) {
        if (!readIntInRange("Ukuran kontainer [20/40]: ", 20, 40, size)) {
            running = false;
            return;
        }
        if (kebutuhanTEU(size) == -1) {
            std::cout << "Registrasi ditolak: ukuran harus tepat 20 atau 40 kaki. Berat dan pemilik belum diminta.\n";
        } else {
            validSize = true;
        }
    }

    double weight = 0.0;
    std::string owner;
    if (!readPositiveDouble("Berat kontainer (ton, gunakan titik desimal): ", weight,
                            MAX_CONTAINER_WEIGHT_TON) ||
        !readRequiredText("Nama pemilik: ", owner, 100U)) {
        running = false;
        return;
    }

    if (containerCount() >= MAX_CONTAINER_RECORDS) {
        std::cout << "Batas simulasi tercapai: maksimal " << MAX_CONTAINER_RECORDS
                  << " registrasi kontainer.\n";
    } else if (findNodeBST(rootBST_, number) != nullptr) {
        std::cout << "Registrasi ditolak: nomor kontainer sudah ada di BST.\n";
    } else {
        InfoBST info{number, size, weight, owner, StatusKontainer::TERDAFTAR, ""};
        if (insertNodeBST(rootBST_, info)) {
            std::cout << "Kontainer berhasil didaftarkan ke BST dengan status TERDAFTAR.\n";
        } else {
            std::cout << "Gagal alokasi node BST. Data tidak berubah.\n";
        }
    }
}

bool Application::loadContainerInternal(const std::string& shipCode,
                                        const std::string& containerNumber,
                                        const std::string& cargo,
                                        std::string& message) {
    message.clear();

    if (!mllVerifyAllOwnership(daftarKapal_)) {
        message = "Pemuatan dibatalkan: preflight integritas ownership MLL gagal "
                  "(kepemilikan, link Parent/Child, atau siklus pointer). Audit diperlukan.";
        return false;
    }

    ElmKapal* ship = findKapal(daftarKapal_, shipCode);
    NodeBST* record = findNodeBST(rootBST_, containerNumber);
    bool valid = true;

    if (ship == nullptr) {
        valid = false;
        message = "Kapal tidak ditemukan.";
    } else if (record == nullptr) {
        valid = false;
        message = "Kontainer belum terdaftar pada BST.";
    } else if (!shipChildrenMatchAggregates(*ship)) {
        valid = false;
        message = "Agregat TEU/berat kapal tujuan tidak sinkron dengan hasil traversal Child; pemuatan dibatalkan.";
    } else if (record->info.status == StatusKontainer::DIMUAT) {
        valid = false;
        message = "Kontainer sedang DIMUAT; relasi ganda ditolak.";
    } else if (record->info.status != StatusKontainer::TERDAFTAR &&
               record->info.status != StatusKontainer::DIBONGKAR) {
        valid = false;
        message = "Status kontainer tidak dikenali.";
    } else if (trimText(cargo).empty() || cargo.size() > MAX_CARGO_LENGTH) {
        valid = false;
        message = "Isi muatan wajib diisi dan maksimal 120 karakter.";
    } else if (!isPositiveFinite(record->info.beratTon) ||
               record->info.beratTon > MAX_CONTAINER_WEIGHT_TON) {
        valid = false;
        message = "Metadata berat kontainer tidak valid.";
    }

    int required = -1;
    if (record != nullptr) {
        required = kebutuhanTEU(record->info.ukuranKaki);
    }
    if (valid && required == -1) {
        valid = false;
        message = "Ukuran kontainer tidak valid.";
    }
    if (valid && hitungKapalDariKontainer(daftarKapal_, containerNumber) != 0) {
        valid = false;
        message = "Relasi MLL sudah ada atau tidak konsisten.";
    }
    if (valid && (ship->info.teuTerpakai < 0 || ship->info.kapasitasTEU <= 0 ||
                  ship->info.teuTerpakai > ship->info.kapasitasTEU ||
                  ship->info.teuTerpakai > ship->info.kapasitasTEU - required)) {
        valid = false;
        message = "Kapasitas kapal tidak mencukupi atau agregat TEU tidak valid. Sisa TEU: " +
                  std::to_string(ship->info.kapasitasTEU - ship->info.teuTerpakai) + ".";
    }
    if (valid && ship->info.totalBeratTon >
                     std::numeric_limits<double>::max() - record->info.beratTon) {
        valid = false;
        message = "Penambahan berat berisiko melampaui rentang numerik.";
    }

    if (valid) {
        InfoKontainer childInfo{containerNumber, record->info.ukuranKaki, trimText(cargo),
                                record->info.beratTon, record->info.pemilik};
        ElmKontainer* child = createElmKontainer(childInfo);
        if (child == nullptr) {
            valid = false;
            message = "Alokasi Child gagal. Tidak ada data yang diubah.";
        } else if (!insertFirstKontainer(daftarKapal_, ship, child)) {
            delete child;
            valid = false;
            message = "Insert Child gagal. Tidak ada data yang diubah.";
        } else {
            ship->info.teuTerpakai += required;
            ship->info.totalBeratTon += record->info.beratTon;
            record->info.status = StatusKontainer::DIMUAT;
            record->info.kodeKapal = shipCode;
            message = "Pemuatan berhasil. Status BST menjadi DIMUAT.";
        }
    }
    return valid;
}

void Application::loadContainer(bool& running) {
    std::string shipCode;
    std::string rawNumber;
    std::string cargo;
    if (!readRequiredText("Kode kapal tujuan: ", shipCode, 24U) ||
        !readRequiredText("Nomor kontainer: ", rawNumber, 32U) ||
        !readRequiredText("Isi muatan: ", cargo, MAX_CARGO_LENGTH)) {
        running = false;
    } else {
        std::string number;
        std::string reason;
        if (!validateContainerNumber(rawNumber, number, reason)) {
            std::cout << "Pemuatan ditolak: " << reason << "\n";
        } else {
            std::string message;
            const bool success = loadContainerInternal(toUpperAscii(shipCode), number, cargo, message);
            std::cout << message << "\n";
            if (success) {
                const ElmKapal* ship = findKapal(daftarKapal_, toUpperAscii(shipCode));
                if (ship != nullptr) {
                    std::cout << "Sisa kapasitas: " << ship->info.kapasitasTEU - ship->info.teuTerpakai << " TEU.\n";
                }
            }
        }
    }
}

bool Application::unloadContainerInternal(const std::string& shipCode,
                                          const std::string& containerNumber,
                                          std::string& message) {
    message.clear();

    if (!mllVerifyAllOwnership(daftarKapal_)) {
        message = "Pembongkaran dibatalkan: preflight integritas ownership MLL gagal "
                  "(kepemilikan, link Parent/Child, atau siklus pointer). Audit diperlukan.";
        return false;
    }

    ElmKapal* ship = findKapal(daftarKapal_, shipCode);
    NodeBST* record = findNodeBST(rootBST_, containerNumber);
    bool valid = true;

    if (ship == nullptr || record == nullptr) {
        valid = false;
        message = "Kapal atau kontainer tidak ditemukan.";
    } else if (record->info.status != StatusKontainer::DIMUAT || record->info.kodeKapal != shipCode) {
        valid = false;
        message = "Status atau kode kapal aktif tidak cocok.";
    } else if (!shipChildrenMatchAggregates(*ship)) {
        valid = false;
        message = "Agregat TEU/berat kapal asal tidak sinkron dengan hasil traversal Child; pembongkaran dibatalkan.";
    } else {
        ElmKontainer* child = findKontainer(ship, containerNumber);
        if (child == nullptr) {
            valid = false;
            message = "Child aktif tidak ditemukan. Data tidak diubah.";
        } else if (hitungKapalDariKontainer(daftarKapal_, containerNumber) != 1 ||
                   !sameContainerData(child->info, record->info)) {
            valid = false;
            message = "Relasi Child tidak unik atau metadata Child/BST tidak cocok. Data tidak diubah.";
        } else {
            ElmKontainer* detached = detachKontainer(ship, containerNumber);
            if (detached == nullptr) {
                valid = false;
                message = "Pelepasan Child gagal. Data tidak diubah.";
            } else {
                record->info.status = StatusKontainer::DIBONGKAR;

                if (ship->firstKontainer == nullptr) {
                    // An empty ship must have exact zero aggregates, not a floating-point residue.
                    ship->info.teuTerpakai = 0;
                    ship->info.totalBeratTon = 0.0;
                } else {
                    int remainingTEU = 0;
                    double remainingWeight = 0.0;
                    const ElmKontainer* remaining = ship->firstKontainer;
                    while (remaining != nullptr) {
                        remainingTEU += kebutuhanTEU(remaining->info.ukuranKaki);
                        remainingWeight += remaining->info.beratTon;
                        remaining = remaining->next;
                    }
                    ship->info.teuTerpakai = remainingTEU;
                    ship->info.totalBeratTon = remainingWeight;
                }

                delete detached;
                message = "Pembongkaran berhasil. BST dipertahankan dengan status DIBONGKAR.";
            }
        }
    }
    return valid;
}

void Application::unloadContainer(bool& running) {
    std::string shipCode;
    std::string rawNumber;
    if (!readRequiredText("Kode kapal asal: ", shipCode, 24U) ||
        !readRequiredText("Nomor kontainer: ", rawNumber, 32U)) {
        running = false;
    } else {
        std::string number;
        std::string reason;
        if (!validateContainerNumber(rawNumber, number, reason)) {
            std::cout << "Pembongkaran ditolak: " << reason << "\n";
        } else {
            std::string message;
            const bool success = unloadContainerInternal(toUpperAscii(shipCode), number, message);
            std::cout << message << "\n";
            if (success) {
                const ElmKapal* ship = findKapal(daftarKapal_, toUpperAscii(shipCode));
                if (ship != nullptr) {
                    std::cout << "Sisa kapasitas kapal: " << ship->info.kapasitasTEU - ship->info.teuTerpakai << " TEU.\n";
                }
            }
        }
    }
}

void Application::printContainerRecord(const InfoBST& info) const {
    std::cout << "Nomor       : " << info.nomorKontainer << "\n";
    std::cout << "Ukuran      : " << info.ukuranKaki << " kaki (" << kebutuhanTEU(info.ukuranKaki) << " TEU)\n";
    std::cout << "Berat       : " << formatBeratTon(info.beratTon) << " ton\n";
    std::cout << "Pemilik     : " << info.pemilik << "\n";
    std::cout << "Status lokal: " << statusToString(info.status) << "\n";
    if (!info.kodeKapal.empty()) {
        std::cout << "Kapal       : " << info.kodeKapal;
        if (info.status == StatusKontainer::DIBONGKAR) {
            std::cout << " (kapal terakhir)";
        }
        std::cout << "\n";
    } else {
        std::cout << "Kapal       : belum memiliki relasi kapal.\n";
    }
}

void Application::trackContainer(bool& running) const {
    std::string rawNumber;
    if (!readRequiredText("Masukkan nomor kontainer untuk pelacakan: ", rawNumber, 32U)) {
        running = false;
    } else {
        std::string number;
        std::string reason;
        if (!validateContainerNumber(rawNumber, number, reason)) {
            std::cout << "Pencarian dihentikan: " << reason << "\n";
        } else {
            const NodeBST* record = findNodeBST(rootBST_, number);
            if (record == nullptr) {
                std::cout << "Nomor tidak ditemukan pada registri BST lokal.\n";
            } else {
                printLine();
                std::cout << "HASIL TRACKING LOKAL\n";
                printContainerRecord(record->info);
                if (record->info.status == StatusKontainer::DIMUAT) {
                    const ElmKapal* ship = findKapal(daftarKapal_, record->info.kodeKapal);
                    const ElmKontainer* child = findKontainer(ship, number);
                    if (ship != nullptr && child != nullptr) {
                        std::cout << "Verifikasi relasi: OK — ditemukan pada MLL kapal " << ship->info.kodeKapal << ".\n";
                    } else {
                        std::cout << "PERINGATAN: metadata BST menyatakan DIMUAT tetapi relasi MLL tidak ditemukan.\n";
                    }
                    std::cout << "Saran sistem: lakukan pembongkaran (menu 4) atau transshipment (menu 8) bila diperlukan.\n";
                } else if (record->info.status == StatusKontainer::DIBONGKAR) {
                    std::cout << "Milestone lokal: Child sudah dilepas dari daftar kapal.\n";
                    std::cout << "Saran sistem: kontainer dapat dimuat kembali (menu 3) atau dihapus permanen (menu 11).\n";
                } else {
                    std::cout << "Milestone lokal: kontainer sudah terdaftar, belum dimuat.\n";
                    std::cout << "Saran sistem: periksa sisa TEU kapal, lalu gunakan menu 3 untuk memuat.\n";
                }
                if (prefixCOSCO(number)) {
                    std::cout << "Deteksi awalan: prefix ini tercantum pada halaman COSCO Tracktainer.\n";
                }
                std::cout << "Batasan: ini status dari data program lokal, bukan posisi GPS/AIS atau status real-time carrier.\n";
                printLine();
            }
        }
    }
}

void Application::permanentDeleteContainer(bool& running) {
    if (!mllVerifyAllOwnership(daftarKapal_)) {
        std::cout << "Penghapusan kontainer dibatalkan: preflight integritas ownership MLL gagal "
                     "(kepemilikan, link Parent/Child, atau siklus pointer). Audit diperlukan.\n";
        return;
    }

    std::string rawNumber;
    bool confirmed = false;
    if (!readRequiredText("Nomor kontainer yang akan dihapus permanen: ", rawNumber, 32U)) {
        running = false;
        return;
    }

    std::string number;
    std::string reason;
    if (!validateContainerNumber(rawNumber, number, reason)) {
        std::cout << "Penghapusan ditolak: " << reason << "\n";
        return;
    }

    NodeBST* record = findNodeBST(rootBST_, number);
    if (record == nullptr) {
        std::cout << "Nomor tidak ditemukan pada BST.\n";
        return;
    }
    if (!readYesNo("Hapus permanen dari MLL/BST? [Y/T]: ", confirmed)) {
        running = false;
        return;
    }
    if (!confirmed) {
        std::cout << "Penghapusan dibatalkan pengguna.\n";
        return;
    }

    ElmKapal* ownerShip = nullptr;
    if (record->info.status == StatusKontainer::DIMUAT) {
        ownerShip = findKapal(daftarKapal_, record->info.kodeKapal);
        if (ownerShip == nullptr) {
            std::cout << "Dibatalkan: Parent kapal aktif tidak ditemukan.\n";
            return;
        }
        if (!shipChildrenMatchAggregates(*ownerShip)) {
            std::cout << "Dibatalkan: agregat TEU/berat kapal tidak sinkron dengan seluruh Child; audit diperlukan.\n";
            return;
        }

        const ElmKontainer* activeChild = findKontainer(ownerShip, number);
        if (activeChild == nullptr ||
            hitungKapalDariKontainer(daftarKapal_, number) != 1 ||
            !sameContainerData(activeChild->info, record->info)) {
            std::cout << "Dibatalkan: relasi MLL dan metadata BST tidak cocok.\n";
            return;
        }
    } else if (record->info.status == StatusKontainer::TERDAFTAR ||
               record->info.status == StatusKontainer::DIBONGKAR) {
        // The global ownership preflight makes this traversal safe; no active Child may
        // remain for a registry record that is not in DIMUAT state.
        if (hitungKapalDariKontainer(daftarKapal_, number) != 0) {
            std::cout << "Dibatalkan: ditemukan orphan/ghost Child aktif untuk status non-DIMUAT.\n";
            return;
        }
    } else {
        std::cout << "Dibatalkan: status BST tidak dikenali; node tidak dihapus.\n";
        return;
    }

    if (ownerShip != nullptr) {
        ElmKontainer* detached = detachKontainer(ownerShip, number);
        if (detached == nullptr) {
            std::cout << "Dibatalkan: Child gagal dilepas; node BST dipertahankan.\n";
            return;
        }

        if (ownerShip->firstKontainer == nullptr) {
            // Normalize the empty Parent to exact zero after its last Child is removed.
            ownerShip->info.teuTerpakai = 0;
            ownerShip->info.totalBeratTon = 0.0;
        } else {
            int remainingTEU = 0;
            double remainingWeight = 0.0;
            const ElmKontainer* remaining = ownerShip->firstKontainer;
            while (remaining != nullptr) {
                remainingTEU += kebutuhanTEU(remaining->info.ukuranKaki);
                remainingWeight += remaining->info.beratTon;
                remaining = remaining->next;
            }
            ownerShip->info.teuTerpakai = remainingTEU;
            ownerShip->info.totalBeratTon = remainingWeight;
        }
        delete detached;
    }

    if (deleteNodeBST(rootBST_, number)) {
        std::cout << "Kontainer berhasil dihapus permanen dari MLL (bila aktif) dan BST.\n";
    } else {
        std::cout << "Node BST tidak berhasil dihapus.\n";
    }
}
