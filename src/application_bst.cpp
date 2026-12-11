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

void Application::showBSTMenu(bool& running) const {
    bool inMenu = true;
    while (inMenu && running) {
        std::cout << "\nOPERASI BST\n";
        std::cout << " 1. Inorder (key terurut)\n";
        std::cout << " 2. Preorder\n";
        std::cout << " 3. Postorder\n";
        std::cout << " 4. Minimum dan maksimum key\n";
        std::cout << " 5. Diagram BST + analisis tinggi/balance factor\n";
        std::cout << " 6. Cari nomor kontainer\n";
        std::cout << " 0. Kembali\n";
        int choice = -1;
        if (!readIntInRange("Pilihan [0-6]: ", 0, 6, choice)) {
            running = false;
            inMenu = false;
        } else if (choice == 1) {
            std::cout << "Inorder: ";
            inorderBST(rootBST_);
            std::cout << "\n";
        } else if (choice == 2) {
            std::cout << "Preorder: ";
            preorderBST(rootBST_);
            std::cout << "\n";
        } else if (choice == 3) {
            std::cout << "Postorder: ";
            postorderBST(rootBST_);
            std::cout << "\n";
        } else if (choice == 4) {
            const NodeBST* minimum = minNodeBST(rootBST_);
            const NodeBST* maximum = maxNodeBST(rootBST_);
            if (minimum == nullptr || maximum == nullptr) {
                std::cout << "BST kosong.\n";
            } else {
                std::cout << "Minimum: " << minimum->info.nomorKontainer << "\n";
                std::cout << "Maksimum: " << maximum->info.nomorKontainer << "\n";
            }
        } else if (choice == 5) {
            std::cout << "Diagram sideways (kanan berada di atas):\n";
            tampilkanBSTMenyamping(rootBST_);
            const int height = tinggiPohonBST(rootBST_);
            const int count = jumlahNodeBST(rootBST_);
            const int unbalanced = jumlahNodeTidakSeimbang(rootBST_);
            std::cout << "Jumlah node: " << count << " | Tinggi (leaf=1, kosong=0): " << height
                      << " | Node dengan |BF| > 1: " << unbalanced << "\n";
            if (unbalanced > 0) {
                std::cout << "PERINGATAN: BST cenderung tidak seimbang. Operasi search/insert/delete O(h) dapat memburuk hingga O(n).\n";
            } else if (count > 0) {
                std::cout << "Tidak ada node dengan |BF| > 1 pada pemeriksaan lokal ini.\n";
            }
            std::cout << "Mode tetap BST biasa sesuai rancangan Tahap 1; tidak ada rotasi AVL otomatis.\n";
        } else if (choice == 6) {
            std::string rawNumber;
            if (!readRequiredText("Nomor kontainer yang dicari: ", rawNumber, 32U)) {
                running = false;
                inMenu = false;
            } else {
                std::string number;
                std::string reason;
                if (!validateContainerNumber(rawNumber, number, reason)) {
                    std::cout << "Format ditolak: " << reason << "\n";
                } else {
                    const NodeBST* record = findNodeBST(rootBST_, number);
                    if (record == nullptr) {
                        std::cout << "Key tidak ditemukan.\n";
                    } else {
                        printContainerRecord(record->info);
                    }
                }
            }
        } else if (choice == 0) {
            inMenu = false;
        }
    }
}
