#ifndef MODELS_HPP
#define MODELS_HPP

#include <string>

enum class StatusKontainer {
    TERDAFTAR,
    DIMUAT,
    DIBONGKAR
};

struct InfoKapal {
    std::string kodeKapal;
    std::string nama;
    std::string negaraAsal;
    int kapasitasTEU;
    int teuTerpakai;
    double totalBeratTon;
};

struct InfoKontainer {
    std::string nomorKontainer;
    int ukuranKaki;
    std::string isiMuatan;
    double beratTon;
    std::string pemilik;
};

struct ElmKapal;
struct ListKapal;

struct ElmKontainer {
    InfoKontainer info;
    ElmKontainer* next;
    const ElmKapal* ownerShip = nullptr;
};

struct ElmKapal {
    InfoKapal info;
    ElmKapal* next;
    ElmKontainer* firstKontainer;
    const ListKapal* ownerList = nullptr;
};

struct ListKapal {
    ElmKapal* first;
    ElmKapal* last;
};

struct InfoBST {
    std::string nomorKontainer;
    int ukuranKaki;
    double beratTon;
    std::string pemilik;
    StatusKontainer status;
    std::string kodeKapal;
};

struct NodeBST {
    InfoBST info;
    NodeBST* left;
    NodeBST* right;
};

struct ElmPemilik {
    std::string namaPemilik;
    int jumlah;
    ElmPemilik* next;
};

struct ListPemilik {
    ElmPemilik* first;
};

struct ElmNegara {
    std::string negara;
    double totalBeratTon;
    int jumlahKapal;
    ElmNegara* next;
};

struct ListNegara {
    ElmNegara* first;
};

std::string statusToString(StatusKontainer status);

#endif
