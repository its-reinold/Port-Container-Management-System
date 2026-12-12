#include "mll.hpp"
#include "validation.hpp"

#include <iostream>
#include <new>

namespace {

void breakParentCycle(ElmKapal* head) {
    ElmKapal* slow = head;
    ElmKapal* fast = head;
    do {
        if (fast == nullptr || fast->next == nullptr) return;
        slow = slow->next;
        fast = fast->next->next;
    } while (slow != fast);
    slow = head;
    while (slow != fast) {
        slow = slow->next;
        fast = fast->next;
    }
    ElmKapal* tail = slow;
    while (tail->next != slow) tail = tail->next;
    tail->next = nullptr;
}

void breakChildCycle(ElmKontainer* head) {
    ElmKontainer* slow = head;
    ElmKontainer* fast = head;
    do {
        if (fast == nullptr || fast->next == nullptr) return;
        slow = slow->next;
        fast = fast->next->next;
    } while (slow != fast);
    slow = head;
    while (slow != fast) {
        slow = slow->next;
        fast = fast->next;
    }
    ElmKontainer* tail = slow;
    while (tail->next != slow) tail = tail->next;
    tail->next = nullptr;
}

bool ownershipConsistent(const ListKapal& list) {
    return mllVerifyAllOwnership(list);
}

} // namespace

void createListKapal(ListKapal& list) {
    list.first = nullptr;
    list.last = nullptr;
}

ElmKapal* createElmKapal(const InfoKapal& info) {
    return new (std::nothrow) ElmKapal{info, nullptr, nullptr};
}

ElmKontainer* createElmKontainer(const InfoKontainer& info) {
    return new (std::nothrow) ElmKontainer{info, nullptr};
}

bool mllHasParentCycle(const ListKapal& list) {
    const ElmKapal* slow = list.first;
    const ElmKapal* fast = list.first;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
}

bool mllHasChildCycle(const ElmKapal* kapal) {
    const ElmKontainer* slow = (kapal == nullptr) ? nullptr : kapal->firstKontainer;
    const ElmKontainer* fast = slow;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
}

bool mllVerifyAllOwnership(const ListKapal& list) {
    if (mllHasParentCycle(list) ||
        ((list.first == nullptr) != (list.last == nullptr))) {
        return false;
    }

    const ElmKapal* parent = list.first;
    const ElmKapal* previousParent = nullptr;
    while (parent != nullptr) {
        if (parent->ownerList != &list) return false;
        if (previousParent != nullptr && previousParent->next != parent) return false;
        if (mllHasChildCycle(parent)) return false;

        const ElmKontainer* child = parent->firstKontainer;
        const ElmKontainer* previousChild = nullptr;
        while (child != nullptr) {
            if (child->ownerShip != parent) return false;
            if (previousChild != nullptr && previousChild->next != child) return false;
            previousChild = child;
            child = child->next;
        }

        // The current MLL-00 Child chain is singly linked: its terminal node
        // is verified through the null next pointer; no prev/lastChild fields exist.
        if (previousChild != nullptr && previousChild->next != nullptr) return false;

        previousParent = parent;
        parent = parent->next;
    }

    return previousParent == list.last &&
           (list.last == nullptr || list.last->next == nullptr);
}

bool insertLastKapal(ListKapal& list, ElmKapal* kapal) {
    if (kapal == nullptr || kapal->ownerList != nullptr ||
        kapal->next != nullptr || kapal->firstKontainer != nullptr ||
        !ownershipConsistent(list)) return false;

    if (list.first == nullptr) {
        list.first = kapal;
        list.last = kapal;
    } else {
        list.last->next = kapal;
        list.last = kapal;
    }
    kapal->ownerList = &list;
    return true;
}

bool insertFirstKontainer(const ListKapal& list, ElmKapal* kapal, ElmKontainer* kontainer) {
    if (kapal == nullptr || kontainer == nullptr ||
        kontainer->ownerShip != nullptr || kontainer->next != nullptr ||
        !ownershipConsistent(list) || kapal->ownerList != &list) return false;

    const ElmKapal* currentShip = list.first;
    while (currentShip != nullptr && currentShip != kapal) currentShip = currentShip->next;
    if (currentShip == nullptr) return false;

    kontainer->next = kapal->firstKontainer;
    kontainer->ownerShip = kapal;
    kapal->firstKontainer = kontainer;
    return true;
}

ElmKapal* findKapal(ListKapal& list, const std::string& kodeKapal) {
    ElmKapal* current = list.first;
    ElmKapal* result = nullptr;
    bool found = false;
    while (current != nullptr && !found) {
        if (current->info.kodeKapal == kodeKapal) {
            result = current;
            found = true;
        } else current = current->next;
    }
    return result;
}

const ElmKapal* findKapal(const ListKapal& list, const std::string& kodeKapal) {
    const ElmKapal* current = list.first;
    const ElmKapal* result = nullptr;
    bool found = false;
    while (current != nullptr && !found) {
        if (current->info.kodeKapal == kodeKapal) {
            result = current;
            found = true;
        } else current = current->next;
    }
    return result;
}

ElmKontainer* findKontainer(ElmKapal* kapal, const std::string& nomorKontainer) {
    ElmKontainer* current = (kapal == nullptr) ? nullptr : kapal->firstKontainer;
    ElmKontainer* result = nullptr;
    bool found = false;
    while (current != nullptr && !found) {
        if (current->info.nomorKontainer == nomorKontainer) {
            result = current;
            found = true;
        } else current = current->next;
    }
    return result;
}

const ElmKontainer* findKontainer(const ElmKapal* kapal, const std::string& nomorKontainer) {
    const ElmKontainer* current = (kapal == nullptr) ? nullptr : kapal->firstKontainer;
    const ElmKontainer* result = nullptr;
    bool found = false;
    while (current != nullptr && !found) {
        if (current->info.nomorKontainer == nomorKontainer) {
            result = current;
            found = true;
        } else current = current->next;
    }
    return result;
}

int hitungKontainerDariKapal(const ElmKapal* kapal) {
    int count = 0;
    if (kapal != nullptr) {
        const ElmKontainer* current = kapal->firstKontainer;
        while (current != nullptr) {
            ++count;
            current = current->next;
        }
    }
    return count;
}

int hitungKapalDariKontainer(const ListKapal& list, const std::string& nomorKontainer) {
    int count = 0;
    const ElmKapal* ship = list.first;
    while (ship != nullptr) {
        const ElmKontainer* current = ship->firstKontainer;
        while (current != nullptr) {
            if (current->info.nomorKontainer == nomorKontainer) ++count;
            current = current->next;
        }
        ship = ship->next;
    }
    return count;
}

int hitungSeluruhKontainerAktif(const ListKapal& list) {
    int count = 0;
    const ElmKapal* ship = list.first;
    while (ship != nullptr) {
        count += hitungKontainerDariKapal(ship);
        ship = ship->next;
    }
    return count;
}

ElmKontainer* detachKontainer(ElmKapal* kapal, const std::string& nomorKontainer) {
    if (kapal == nullptr || kapal->ownerList == nullptr || mllHasChildCycle(kapal)) return nullptr;
    ElmKontainer* previous = nullptr;
    ElmKontainer* current = kapal->firstKontainer;
    while (current != nullptr) {
        if (current->ownerShip != kapal) return nullptr;
        if (current->info.nomorKontainer == nomorKontainer) {
            if (previous == nullptr) kapal->firstKontainer = current->next;
            else previous->next = current->next;
            current->next = nullptr;
            current->ownerShip = nullptr;
            return current;
        }
        previous = current;
        current = current->next;
    }
    return nullptr;
}

bool deleteKapal(ListKapal& list, const std::string& kodeKapal) {
    if (!ownershipConsistent(list)) return false;
    ElmKapal* previous = nullptr;
    ElmKapal* current = list.first;
    while (current != nullptr && current->info.kodeKapal != kodeKapal) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr || current->firstKontainer != nullptr) return false;
    if (previous == nullptr) list.first = current->next;
    else previous->next = current->next;
    if (list.last == current) list.last = previous;
    current->ownerList = nullptr;
    current->next = nullptr;
    delete current;
    if (list.first == nullptr) list.last = nullptr;
    return true;
}

void clearListKapal(ListKapal& list) {
    breakParentCycle(list.first);
    ElmKapal* ship = list.first;
    while (ship != nullptr) {
        breakChildCycle(ship->firstKontainer);
        ElmKontainer* container = ship->firstKontainer;
        while (container != nullptr) {
            ElmKontainer* nextContainer = container->next;
            delete container;
            container = nextContainer;
        }
        ElmKapal* nextShip = ship->next;
        delete ship;
        ship = nextShip;
    }
    list.first = nullptr;
    list.last = nullptr;
}

void tampilkanKapalDanKontainer(const ListKapal& list) {
    const ElmKapal* ship = list.first;
    if (ship == nullptr) std::cout << "Belum ada data kapal.\n";
    while (ship != nullptr) {
        const int remaining = ship->info.kapasitasTEU - ship->info.teuTerpakai;
        std::cout << "\n" << ship->info.kodeKapal << " | " << ship->info.nama
                  << " | Negara: " << ship->info.negaraAsal
                  << " | Kapasitas: " << ship->info.kapasitasTEU
                  << " TEU | Terpakai: " << ship->info.teuTerpakai
                  << " TEU | Sisa: " << remaining << " TEU"
                  << " | Berat aktif: " << formatBeratTon(ship->info.totalBeratTon)
                  << " ton\n";
        const ElmKontainer* container = ship->firstKontainer;
        if (container == nullptr) std::cout << "  (Belum ada kontainer aktif)\n";
        while (container != nullptr) {
            std::cout << "  - " << container->info.nomorKontainer
                      << " | " << container->info.ukuranKaki << " kaki"
                      << " | " << formatBeratTon(container->info.beratTon) << " ton"
                      << " | Pemilik: " << container->info.pemilik
                      << " | Muatan: " << container->info.isiMuatan << "\n";
            container = container->next;
        }
        ship = ship->next;
    }
}
