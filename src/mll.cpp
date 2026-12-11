#include "mll.hpp"

#include <iomanip>
#include <iostream>
#include <new>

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

bool insertLastKapal(ListKapal& list, ElmKapal* kapal) {
    bool success = false;
    if (kapal != nullptr && kapal->next == nullptr && kapal->firstKontainer == nullptr) {
        if (list.first == nullptr && list.last == nullptr) {
            list.first = kapal;
            list.last = kapal;
            success = true;
        } else if (list.first != nullptr && list.last != nullptr && list.last->next == nullptr) {
            list.last->next = kapal;
            list.last = kapal;
            success = true;
        }
    }
    return success;
}

bool insertFirstKontainer(ElmKapal* kapal, ElmKontainer* kontainer) {
    bool success = false;
    if (kapal != nullptr && kontainer != nullptr && kontainer->next == nullptr) {
        kontainer->next = kapal->firstKontainer;
        kapal->firstKontainer = kontainer;
        success = true;
    }
    return success;
}

ElmKapal* findKapal(ListKapal& list, const std::string& kodeKapal) {
    ElmKapal* current = list.first;
    ElmKapal* result = nullptr;
    bool found = false;
    while (current != nullptr && !found) {
        if (current->info.kodeKapal == kodeKapal) {
            result = current;
            found = true;
        } else {
            current = current->next;
        }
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
        } else {
            current = current->next;
        }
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
        } else {
            current = current->next;
        }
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
        } else {
            current = current->next;
        }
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
            if (current->info.nomorKontainer == nomorKontainer) {
                ++count;
            }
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
    ElmKontainer* detached = nullptr;
    if (kapal != nullptr) {
        ElmKontainer* previous = nullptr;
        ElmKontainer* current = kapal->firstKontainer;
        bool found = false;
        while (current != nullptr && !found) {
            if (current->info.nomorKontainer == nomorKontainer) {
                found = true;
            } else {
                previous = current;
                current = current->next;
            }
        }
        if (found) {
            if (previous == nullptr) {
                kapal->firstKontainer = current->next;
            } else {
                previous->next = current->next;
            }
            current->next = nullptr;
            detached = current;
        }
    }
    return detached;
}

bool deleteKapal(ListKapal& list, const std::string& kodeKapal) {
    ElmKapal* previous = nullptr;
    ElmKapal* current = list.first;
    while (current != nullptr && current->info.kodeKapal != kodeKapal) {
        previous = current;
        current = current->next;
    }

    // The MLL primitive never discards Child nodes implicitly.
    if (current == nullptr || current->firstKontainer != nullptr) {
        return false;
    }

    if (previous == nullptr) {
        list.first = current->next;
    } else {
        previous->next = current->next;
    }

    if (list.last == current) {
        list.last = previous;
    }

    delete current;
    if (list.first == nullptr) {
        list.last = nullptr;
    }
    return true;
}

void clearListKapal(ListKapal& list) {
    ElmKapal* ship = list.first;
    while (ship != nullptr) {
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
    if (ship == nullptr) {
        std::cout << "Belum ada data kapal.\n";
    }
    while (ship != nullptr) {
        const int remaining = ship->info.kapasitasTEU - ship->info.teuTerpakai;
        std::cout << "\n" << ship->info.kodeKapal << " | " << ship->info.nama
                  << " | Negara: " << ship->info.negaraAsal
                  << " | Kapasitas: " << ship->info.kapasitasTEU
                  << " TEU | Terpakai: " << ship->info.teuTerpakai
                  << " TEU | Sisa: " << remaining << " TEU"
                  << " | Berat aktif: " << std::fixed << std::setprecision(2)
                  << ship->info.totalBeratTon << " ton\n";

        const ElmKontainer* container = ship->firstKontainer;
        if (container == nullptr) {
            std::cout << "  (Belum ada kontainer aktif)\n";
        }
        while (container != nullptr) {
            std::cout << "  - " << container->info.nomorKontainer
                      << " | " << container->info.ukuranKaki << " kaki"
                      << " | " << container->info.beratTon << " ton"
                      << " | Pemilik: " << container->info.pemilik
                      << " | Muatan: " << container->info.isiMuatan << "\n";
            container = container->next;
        }
        ship = ship->next;
    }
}
