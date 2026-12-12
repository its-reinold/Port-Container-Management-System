#ifndef APPLICATION_INTERNAL_HPP
#define APPLICATION_INTERNAL_HPP

#include "models.hpp"
#include "mll.hpp"
#include "validation.hpp"

#include <cmath>
#include <cstddef>
#include <iostream>
#include <limits>
#include <new>
#include <string>

namespace app_detail {

inline constexpr int MAX_SHIP_RECORDS = 500;
inline constexpr int MAX_CONTAINER_RECORDS = 500;
inline constexpr double MAX_CONTAINER_WEIGHT_TON = 30.0;
inline constexpr std::size_t MAX_CARGO_LENGTH = 120U;

inline void recomputeShipAggregates(ElmKapal& ship) {
    int calculatedTEU = 0;
    double calculatedWeight = 0.0;
    const ElmKontainer* child = ship.firstKontainer;
    while (child != nullptr) {
        calculatedTEU += kebutuhanTEU(child->info.ukuranKaki);
        calculatedWeight += child->info.beratTon;
        child = child->next;
    }
    ship.info.teuTerpakai = calculatedTEU;
    ship.info.totalBeratTon = calculatedWeight;
}

inline void printLine() {
    std::cout << std::string(70U, '=') << '\n';
}

inline bool sameContainerData(const InfoKontainer& child, const InfoBST& registry) {
    return child.nomorKontainer == registry.nomorKontainer &&
           child.ukuranKaki == registry.ukuranKaki &&
           child.beratTon == registry.beratTon &&
           child.pemilik == registry.pemilik;
}

inline bool relativeWeightEqual(double left, double right) {
    if (!std::isfinite(left) || !std::isfinite(right)) return false;
    if (left == right) return true;
    const double scale = (std::fabs(left) > std::fabs(right))
                             ? std::fabs(left) : std::fabs(right);
    return scale > 0.0 && std::fabs(left - right) <= scale * 1e-12;
}

inline bool shipChildrenMatchAggregates(const ElmKapal& ship) {
    if (mllHasChildCycle(&ship) || ship.info.kapasitasTEU <= 0 ||
        ship.info.teuTerpakai < 0 || ship.info.teuTerpakai > ship.info.kapasitasTEU ||
        !std::isfinite(ship.info.totalBeratTon) || ship.info.totalBeratTon < 0.0) {
        return false;
    }
    int calculatedTEU = 0;
    double calculatedWeight = 0.0;
    const ElmKontainer* child = ship.firstKontainer;
    while (child != nullptr) {
        const int requiredTEU = kebutuhanTEU(child->info.ukuranKaki);
        if (child->ownerShip != &ship || requiredTEU < 1 ||
            !isPositiveFinite(child->info.beratTon) ||
            child->info.beratTon > MAX_CONTAINER_WEIGHT_TON ||
            calculatedTEU > std::numeric_limits<int>::max() - requiredTEU) {
            return false;
        }
        calculatedTEU += requiredTEU;
        calculatedWeight += child->info.beratTon;
        if (!std::isfinite(calculatedWeight)) return false;
        child = child->next;
    }
    return calculatedTEU == ship.info.teuTerpakai &&
           calculatedTEU <= ship.info.kapasitasTEU &&
           relativeWeightEqual(calculatedWeight, ship.info.totalBeratTon);
}

// Historical BST references keep a ship code reserved after its Parent is deleted.
inline bool bstReferencesShipCode(const NodeBST* node, const std::string& shipCode) {
    if (node == nullptr) {
        return false;
    }
    return node->info.kodeKapal == shipCode ||
           bstReferencesShipCode(node->left, shipCode) ||
           bstReferencesShipCode(node->right, shipCode);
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
