#ifndef APPLICATION_INTERNAL_HPP
#define APPLICATION_INTERNAL_HPP

#include "models.hpp"
#include "validation.hpp"

#include <cmath>
#include <cstddef>
#include <iostream>
#include <new>
#include <string>

namespace app_detail {

inline constexpr int MAX_SHIP_RECORDS = 500;
inline constexpr int MAX_CONTAINER_RECORDS = 500;
inline constexpr double MAX_CONTAINER_WEIGHT_TON = 30.0;
inline constexpr double WEIGHT_ROUNDING_TOLERANCE_TON = 1e-9;
inline constexpr std::size_t MAX_CARGO_LENGTH = 120U;

inline void printLine() {
    std::cout << std::string(70U, '=') << '\n';
}

inline bool sameContainerData(const InfoKontainer& child, const InfoBST& registry) {
    return child.nomorKontainer == registry.nomorKontainer &&
           child.ukuranKaki == registry.ukuranKaki &&
           hampirSama(child.beratTon, registry.beratTon) &&
           child.pemilik == registry.pemilik;
}

inline bool isAsciiWhitespace(unsigned char character) {
    return character == ' ' || character == '\\t' || character == '\\n' ||
           character == '\\r' || character == '\\f' || character == '\\v';
}

inline std::string normalizeDisplayText(const std::string& value) {
    std::string result;
    bool pendingSpace = false;
    for (unsigned char character : value) {
        if (isAsciiWhitespace(character)) {
            pendingSpace = !result.empty();
        } else {
            if (pendingSpace) {
                result.push_back(' ');
            }
            pendingSpace = false;
            result.push_back(static_cast<char>(character));
        }
    }
    return result;
}

inline std::string normalizeGroupingKey(const std::string& value) {
    std::string result = normalizeDisplayText(value);
    for (char& character : result) {
        if (character >= 'a' && character <= 'z') {
            character = static_cast<char>(character - 'a' + 'A');
        }
    }
    return result;
}

inline bool tambahAtauHitungPemilik(ListPemilik& list, const std::string& name) {
    const std::string displayName = normalizeDisplayText(name);
    const std::string comparisonKey = normalizeGroupingKey(displayName);
    ElmPemilik* current = list.first;
    bool found = false;
    while (current != nullptr && !found) {
        if (normalizeGroupingKey(current->namaPemilik) == comparisonKey) {
            ++current->jumlah;
            found = true;
        } else {
            current = current->next;
        }
    }

    if (!found) {
        ElmPemilik* node = new (std::nothrow) ElmPemilik{displayName, 1, list.first};
        if (node == nullptr) {
            return false;
        }
        list.first = node;
    }
    return true;
}

inline bool akumulasiPemilikBST(const NodeBST* node, ListPemilik& list) {
    if (node == nullptr) {
        return true;
    }
    if (!tambahAtauHitungPemilik(list, node->info.pemilik)) {
        return false;
    }
    return akumulasiPemilikBST(node->left, list) && akumulasiPemilikBST(node->right, list);
}

inline void clearListPemilik(ListPemilik& list) {
    while (list.first != nullptr) {
        ElmPemilik* temporary = list.first;
        list.first = list.first->next;
        delete temporary;
    }
}

inline bool tambahAtauAkumulasiNegara(ListNegara& list, const std::string& country, double weight) {
    const std::string displayCountry = normalizeDisplayText(country);
    const std::string comparisonKey = normalizeGroupingKey(displayCountry);
    ElmNegara* current = list.first;
    while (current != nullptr) {
        if (normalizeGroupingKey(current->negara) == comparisonKey) {
            current->totalBeratTon += weight;
            ++current->jumlahKapal;
            return true;
        }
        current = current->next;
    }

    ElmNegara* node = new (std::nothrow) ElmNegara{displayCountry, weight, 1, list.first};
    if (node == nullptr) {
        return false;
    }
    list.first = node;
    return true;
}

inline void clearListNegara(ListNegara& list) {
    while (list.first != nullptr) {
        ElmNegara* temporary = list.first;
        list.first = list.first->next;
        delete temporary;
    }
}

inline int countDimuatBST(const NodeBST* node) {
    if (node == nullptr) {
        return 0;
    }
    const int current = (node->info.status == StatusKontainer::DIMUAT) ? 1 : 0;
    return current + countDimuatBST(node->left) + countDimuatBST(node->right);
}

inline bool prefixCOSCO(const std::string& number) {
    if (number.size() < 4U) {
        return false;
    }
    const std::string prefix = number.substr(0, 4);
    return prefix == "CCLU" || prefix == "CSNU" || prefix == "CBHU" ||
           prefix == "CSLU" || prefix == "BSDU" || prefix == "LZTU";
}

} // namespace app_detail

#endif
