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

Application::Application() : rootBST_(nullptr) {
    createListKapal(daftarKapal_);
}

Application::~Application() {
    clearListKapal(daftarKapal_);
    clearBST(rootBST_);
}

int Application::containerCount() const {
    return jumlahNodeBST(rootBST_);
}

int Application::shipCount() const {
    int count = 0;
    const ElmKapal* current = daftarKapal_.first;
    while (current != nullptr) {
        ++count;
        current = current->next;
    }
    return count;
}

void Application::printHeader() const {
    printLine();
    std::cout << " SISTEM MANAJEMEN BONGKAR MUAT KONTAINER PELABUHAN\n";
    std::cout << " Multi Linked List MLL-00 + Binary Search Tree\n";
    std::cout << " Mode: Console lokal | Data: memori selama program berjalan\n";
    printLine();
}

void Application::printMainMenu() const {
    std::cout << "\nMENU UTAMA\n";
    std::cout << " 1. Tambah data kapal\n";
    std::cout << " 2. Daftarkan kontainer ke BST\n";
    std::cout << " 3. Muat kontainer ke kapal\n";
    std::cout << " 4. Bongkar kontainer dari kapal\n";
    std::cout << " 5. Lacak kontainer (nomor kontainer)\n";
    std::cout << " 6. Tampilkan kapal dan kontainer aktif\n";
    std::cout << " 7. Laporan kapal terberat dan pemilik terbanyak\n";
    std::cout << " 8. Transshipment antar kapal\n";
    std::cout << " 9. Rekap berat aktif per negara asal kapal\n";
    std::cout << "10. Operasi dan analisis BST\n";
    std::cout << "11. Hapus kontainer permanen\n";
    std::cout << "12. Hapus kapal (auto-unload)\n";
    std::cout << "13. Statistik MLL\n";
    std::cout << "14. Audit konsistensi MLL-BST\n";
    std::cout << "15. Referensi pelacakan eksternal (COSCO/Tracktainer)\n";
    std::cout << " 0. Keluar\n";
    printLine();
}

void Application::run() {
    printHeader();
    std::cout << "Pilih cara memulai:\n";
    std::cout << " 1. Muat data demo dari laporan (3 kapal, 6 kontainer)\n";
    std::cout << " 2. Mulai dari data kosong\n";
    int startChoice = 0;
    bool running = readIntInRange("Pilihan [1-2]: ", 1, 2, startChoice);
    if (running && startChoice == 1) {
        const bool loaded = loadDemoData(std::cout);
        if (!loaded) {
            std::cout << "Data demo tidak dapat dimuat. Periksa pesan di atas.\n";
        }
    }

    while (running) {
        printMainMenu();
        int choice = -1;
        if (!readIntInRange("Pilih menu [0-15]: ", 0, 15, choice)) {
            running = false;
        } else {
            handleMenuChoice(choice, running);
        }
    }
    std::cout << "\nProgram ditutup. Seluruh node MLL dan BST dibersihkan dari memori.\n";
}

void Application::handleMenuChoice(int choice, bool& running) {
    if (choice == 1) {
        addShip(running);
    } else if (choice == 2) {
        registerContainer(running);
    } else if (choice == 3) {
        loadContainer(running);
    } else if (choice == 4) {
        unloadContainer(running);
    } else if (choice == 5) {
        trackContainer(running);
    } else if (choice == 6) {
        showShips();
    } else if (choice == 7) {
        showRequiredReports();
    } else if (choice == 8) {
        transshipment(running);
    } else if (choice == 9) {
        countryRecap();
    } else if (choice == 10) {
        showBSTMenu(running);
    } else if (choice == 11) {
        permanentDeleteContainer(running);
    } else if (choice == 12) {
        deleteShip(running);
    } else if (choice == 13) {
        showMLLStatistics();
    } else if (choice == 14) {
        const bool valid = runIntegrityAudit(std::cout);
        if (valid) {
            std::cout << "Audit selesai: tidak ditemukan pelanggaran invariants.\n";
        } else {
            std::cout << "Audit selesai: temukan dan perbaiki ketidaksesuaian yang dilaporkan.\n";
        }
    } else if (choice == 15) {
        std::cout << "\nREFERENSI PELACAKAN EKSTERNAL\n";
        std::cout << "Tracktainer/COSCO: https://tracktainer.com/id/cosco-container-tracking\n";
        std::cout << "Buka tautan secara manual melalui browser.\n";
        std::cout << "Batasan: aplikasi tidak mengirim request API atau mengambil status real-time.\n";
    } else if (choice == 0) {
        running = false;
    }
}
