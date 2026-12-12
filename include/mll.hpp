#ifndef MLL_HPP
#define MLL_HPP

#include "models.hpp"

void createListKapal(ListKapal& list);
ElmKapal* createElmKapal(const InfoKapal& info);
ElmKontainer* createElmKontainer(const InfoKontainer& info);
bool insertLastKapal(ListKapal& list, ElmKapal* kapal);
bool insertFirstKontainer(const ListKapal& list, ElmKapal* kapal, ElmKontainer* kontainer);
bool mllHasParentCycle(const ListKapal& list);
bool mllHasChildCycle(const ElmKapal* kapal);
// Verifies the complete singly linked MLL and all non-owning ownership markers.
bool mllVerifyAllOwnership(const ListKapal& list);
ElmKapal* findKapal(ListKapal& list, const std::string& kodeKapal);
const ElmKapal* findKapal(const ListKapal& list, const std::string& kodeKapal);
ElmKontainer* findKontainer(ElmKapal* kapal, const std::string& nomorKontainer);
const ElmKontainer* findKontainer(const ElmKapal* kapal, const std::string& nomorKontainer);
int hitungKontainerDariKapal(const ElmKapal* kapal);
int hitungKapalDariKontainer(const ListKapal& list, const std::string& nomorKontainer);
int hitungSeluruhKontainerAktif(const ListKapal& list);
ElmKontainer* detachKontainer(ElmKapal* kapal, const std::string& nomorKontainer);
// Deletes only an empty Parent; returns false if it is absent or still has Child nodes.
bool deleteKapal(ListKapal& list, const std::string& kodeKapal);
void clearListKapal(ListKapal& list);
void tampilkanKapalDanKontainer(const ListKapal& list);

#endif
