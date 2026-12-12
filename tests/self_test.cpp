#include "application.hpp"
#include "../src/application_internal.hpp"
#include "bst.hpp"
#include "input.hpp"
#include "mll.hpp"
#include "validation.hpp"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

namespace {

template <typename Tag, typename Tag::type Member>
struct PrivateMemberAccess {
    friend typename Tag::type access(Tag) {
        return Member;
    }
};

struct ApplicationShipListAccess {
    using type = ListKapal Application::*;
    friend type access(ApplicationShipListAccess);
};

struct ApplicationBstRootAccess {
    using type = NodeBST* Application::*;
    friend type access(ApplicationBstRootAccess);
};

template struct PrivateMemberAccess<ApplicationShipListAccess, &Application::daftarKapal_>;
template struct PrivateMemberAccess<ApplicationBstRootAccess, &Application::rootBST_>;

class CinRedirect {
public:
    explicit CinRedirect(std::istream& replacement)
        : original_(std::cin.rdbuf(replacement.rdbuf())) {
        std::cin.clear();
    }

    ~CinRedirect() {
        std::cin.rdbuf(original_);
        std::cin.clear();
    }

    CinRedirect(const CinRedirect&) = delete;
    CinRedirect& operator=(const CinRedirect&) = delete;

private:
    std::streambuf* original_;
};

class CoutRedirect {
public:
    explicit CoutRedirect(std::ostream& replacement)
        : original_(std::cout.rdbuf(replacement.rdbuf())) {}

    ~CoutRedirect() {
        std::cout.rdbuf(original_);
    }

    CoutRedirect(const CoutRedirect&) = delete;
    CoutRedirect& operator=(const CoutRedirect&) = delete;

private:
    std::streambuf* original_;
};

InfoBST makeInfo(const std::string& number) {
    return InfoBST{number, 20, 10.0, "Pemilik Uji", StatusKontainer::TERDAFTAR, ""};
}

void testValidation() {
    const std::string validNumbers[] = {
        "CSQU3054383", "MSKU1234565", "CMAU1122332", "TGHU7654320",
        "TCKU4455668", "TEMU9988772", "TLLU2233440"
    };
    for (const std::string& value : validNumbers) {
        std::string normalized;
        std::string reason;
        assert(validateContainerNumber(value, normalized, reason));
        assert(normalized == value);
    }

    std::string normalized;
    std::string reason;
    assert(!validateContainerNumber("MSKU1234564", normalized, reason));
    assert(!validateContainerNumber("MSKU12345", normalized, reason));
    assert(!validateContainerNumber("MSKX1234565", normalized, reason));
    assert(!validateContainerNumber("CCLU7283610", normalized, reason));
    assert(validateContainerNumber("CCLU7283619", normalized, reason));
    assert(kebutuhanTEU(20) == 1);
    assert(kebutuhanTEU(40) == 2);
    assert(kebutuhanTEU(30) == -1);

    assert(validateShipCode("kpl-001", normalized, reason));
    assert(normalized == "KPL-001");
    assert(!validateShipCode("KPL 001", normalized, reason));
    assert(!validateShipCode("-KPL001", normalized, reason));
    assert(!validateShipCode("A", normalized, reason));
}

void testBoundedInput() {
    std::istringstream source(std::string(300U, 'X') + "\nSAFE\n");
    std::ostringstream output;
    std::streambuf* oldOutput = std::cout.rdbuf(output.rdbuf());
    {
        CinRedirect redirect(source);
        std::string value;
        assert(readRequiredText("Text: ", value, 4U));
        assert(value == "SAFE");
    }
    std::cout.rdbuf(oldOutput);
    assert(output.str().find("Maksimal 4 karakter") != std::string::npos);

    std::istringstream controlSource(std::string("BAD\x1B[31m\nCLEAN\n"));
    std::ostringstream controlOutput;
    oldOutput = std::cout.rdbuf(controlOutput.rdbuf());
    {
        CinRedirect redirect(controlSource);
        std::string value;
        assert(readRequiredText("Text: ", value, 20U));
        assert(value == "CLEAN");
    }
    std::cout.rdbuf(oldOutput);
    assert(controlOutput.str().find("karakter kontrol") != std::string::npos);
}

void testNumericInput() {
    std::istringstream source("nan\ninf\n-1\n12.5junk\n999999.9\n30.0001\n30.0\n");
    std::ostringstream output;
    std::streambuf* oldOutput = std::cout.rdbuf(output.rdbuf());
    {
        CinRedirect redirect(source);
        double value = 0.0;
        assert(readPositiveDouble("Berat: ", value, 30.0));
        assert(value == 30.0);
    }
    std::cout.rdbuf(oldOutput);
    assert(output.str().find("maksimal 30") != std::string::npos);
}

void testSmallPositiveDoubleInput() {
    std::istringstream source("1e-50\n");
    std::ostringstream output;
    std::streambuf* oldOutput = std::cout.rdbuf(output.rdbuf());
    {
        CinRedirect redirect(source);
        double value = 0.0;
        assert(readPositiveDouble("Berat: ", value, 30.0));
        assert(value > 0.0);
        assert(value == 1e-50);
    }
    std::cout.rdbuf(oldOutput);
}

void testBST() {
    NodeBST* root = nullptr;
    const std::string keys[] = {
        "MSKU1234565", "CMAU1122332", "TGHU7654320",
        "TCKU4455668", "TEMU9988772", "TLLU2233440"
    };
    for (const std::string& key : keys) {
        assert(insertNodeBST(root, makeInfo(key)));
    }
    assert(!insertNodeBST(root, makeInfo("MSKU1234565")));
    assert(jumlahNodeBST(root) == 6);
    assert(findNodeBST(root, "CMAU1122332") != nullptr);
    assert(findNodeBST(root, "ABCU1234567") == nullptr);
    assert(validasiUrutanBST(root, nullptr, nullptr));
    assert(minNodeBST(root) != nullptr);
    assert(maxNodeBST(root) != nullptr);
    assert(tinggiPohonBST(root) >= 1);

    assert(deleteNodeBST(root, "MSKU1234565"));
    assert(!deleteNodeBST(root, "MSKU1234565"));
    assert(jumlahNodeBST(root) == 5);
    assert(validasiUrutanBST(root, nullptr, nullptr));
    assert(deleteNodeBST(root, "CMAU1122332"));
    assert(deleteNodeBST(root, "TEMU9988772"));
    assert(deleteNodeBST(root, "TGHU7654320"));
    assert(jumlahNodeBST(root) == 2);
    assert(validasiUrutanBST(root, nullptr, nullptr));
    clearBST(root);
    assert(root == nullptr);
    assert(jumlahNodeBST(root) == 0);
}

void testMLL() {
    ListKapal list{};
    createListKapal(list);
    InfoKapal shipInfo{"KPL-TEST", "Kapal Uji", "Indonesia", 5, 0, 0.0};
    ElmKapal* ship = createElmKapal(shipInfo);
    assert(ship != nullptr);
    assert(insertLastKapal(list, ship));

    InfoKontainer firstInfo{"MSKU1234565", 20, "A", 10.0, "Pemilik"};
    InfoKontainer secondInfo{"CMAU1122332", 40, "B", 20.0, "Pemilik"};
    ElmKontainer* first = createElmKontainer(firstInfo);
    ElmKontainer* second = createElmKontainer(secondInfo);
    assert(first != nullptr && second != nullptr);
    assert(insertFirstKontainer(list, ship, first));
    assert(insertFirstKontainer(list, ship, second));
    assert(ship->firstKontainer == second);
    assert(hitungKontainerDariKapal(ship) == 2);
    assert(hitungKapalDariKontainer(list, "MSKU1234565") == 1);

    ElmKontainer* detached = detachKontainer(ship, "CMAU1122332");
    assert(detached == second);
    assert(detached->next == nullptr);
    delete detached;
    assert(hitungKontainerDariKapal(ship) == 1);
    clearListKapal(list);
    assert(list.first == nullptr && list.last == nullptr);
}

std::string runInputSession(const std::string& input);
std::size_t countOccurrences(const std::string& text, const std::string& value);

void testDeleteKapalPrimitive() {
    ListKapal list{};
    createListKapal(list);

    ElmKapal* first = createElmKapal(InfoKapal{"KPL-A", "Kapal A", "Indonesia", 5, 0, 0.0});
    ElmKapal* middle = createElmKapal(InfoKapal{"KPL-B", "Kapal B", "Indonesia", 5, 0, 0.0});
    ElmKapal* last = createElmKapal(InfoKapal{"KPL-C", "Kapal C", "Indonesia", 5, 0, 0.0});
    assert(first != nullptr && middle != nullptr && last != nullptr);
    assert(insertLastKapal(list, first));
    assert(insertLastKapal(list, middle));
    assert(insertLastKapal(list, last));

    ElmKontainer* child = createElmKontainer(InfoKontainer{"MSKU1234565", 20, "Muatan", 10.0, "Pemilik"});
    assert(child != nullptr);
    assert(insertFirstKontainer(list, middle, child));
    assert(!deleteKapal(list, "KPL-B"));
    assert(list.first == first && list.last == last);
    assert(middle->firstKontainer == child);

    ElmKontainer* detached = detachKontainer(middle, "MSKU1234565");
    assert(detached == child);
    delete detached;

    assert(deleteKapal(list, "KPL-B"));
    assert(list.first == first && list.last == last);
    assert(first->next == last);
    assert(deleteKapal(list, "KPL-A"));
    assert(list.first == last && list.last == last);
    assert(deleteKapal(list, "KPL-C"));
    assert(list.first == nullptr && list.last == nullptr);
    assert(!deleteKapal(list, "KPL-C"));
    clearListKapal(list);
}

void testAsciiWhitespaceNormalizationHelper() {
    assert(normalizeDisplayText("  PT\t  Samudra  ") == "PT Samudra");
    assert(normalizeGroupingKey("  pT\t  sAmUdRa  ") == "PT SAMUDRA");
}

void testCaseInsensitiveOwnerAndCountryGrouping() {
    const std::string transcript = runInputSession(
        "2\n"
        "1\nKPL-ID-1\nKapal A\nIndonesia\n5\n"
        "1\nKPL-ID-2\nKapal B\nindonesia\n5\n"
        "1\nKPL-ID-3\nKapal C\n  INDONESIA   \n5\n"
        "2\nMSKU1234565\n20\n10\nPT Samudra\n"
        "2\nCMAU1122332\n20\n10\npt samudra\n"
        "2\nTGHU7654320\n20\n10\nPT   Samudra\n"
        "7\n"
        "9\n"
        "0\n");
    assert(transcript.find("PT Samudra | 3 kontainer") != std::string::npos);
    assert(transcript.find("Belum ada muatan aktif pada kapal yang terdaftar.") != std::string::npos);
    assert(countOccurrences(transcript, "Indonesia | Kapal: 3 | Berat aktif: 0.00 ton") == 1U);
}

void testContainerSizeRejectedBeforeOtherDetails() {
    const std::string transcript = runInputSession(
        "2\n"
        "2\nMSKU1234565\n30\n20\n10\nPT Samudra\n"
        "0\n");
    const std::size_t rejection = transcript.find("ukuran harus tepat 20 atau 40 kaki");
    const std::size_t weightPrompt = transcript.find("Berat kontainer (ton");
    const std::size_t ownerPrompt = transcript.find("Nama pemilik:");
    assert(rejection != std::string::npos);
    assert(weightPrompt != std::string::npos && weightPrompt > rejection);
    assert(ownerPrompt != std::string::npos && ownerPrompt > weightPrompt);
    assert(transcript.find("Kontainer berhasil didaftarkan ke BST") != std::string::npos);
}

void testExternalReferenceMenuIsSeparate() {
    const std::string transcript = runInputSession("2\n15\n0\n");
    assert(transcript.find("REFERENSI PELACAKAN EKSTERNAL") != std::string::npos);
    assert(transcript.find("Masukkan nomor kontainer untuk pelacakan") == std::string::npos);
    assert(transcript.find("tidak mengirim request API") != std::string::npos);
}

void testUnbalancedDiagnostics() {
    NodeBST* root = nullptr;
    assert(insertNodeBST(root, makeInfo("CMAU1122332")));
    assert(insertNodeBST(root, makeInfo("MSKU1234565")));
    assert(insertNodeBST(root, makeInfo("TCKU4455668")));
    assert(tinggiPohonBST(root) == 3);
    assert(faktorKeseimbangan(root) == -2);
    assert(jumlahNodeTidakSeimbang(root) == 1);
    clearBST(root);
}

void testBSTDiagnosticMetrics() {
    NodeBST* empty = nullptr;
    assert(tinggiPohonBST(empty) == 0);
    assert(jumlahNodeBST(empty) == 0);
    assert(jumlahNodeTidakSeimbang(empty) == 0);
    assert(faktorKeseimbangan(nullptr) == 0);

    NodeBST* balanced = nullptr;
    const std::string balancedKeys[] = {"M", "F", "T", "C", "H", "P", "W"};
    for (const std::string& key : balancedKeys) {
        assert(insertNodeBST(balanced, makeInfo(key)));
    }
    assert(tinggiPohonBST(balanced) == 3);
    assert(jumlahNodeBST(balanced) == 7);
    assert(jumlahNodeTidakSeimbang(balanced) == 0);
    assert(faktorKeseimbangan(balanced) == 0);
    clearBST(balanced);

    NodeBST* uneven = nullptr;
    const std::string unevenKeys[] = {"M", "F", "T", "C", "H", "A"};
    for (const std::string& key : unevenKeys) {
        assert(insertNodeBST(uneven, makeInfo(key)));
    }
    assert(tinggiPohonBST(uneven) == 4);
    assert(jumlahNodeBST(uneven) == 6);
    assert(faktorKeseimbangan(uneven) == 2);
    assert(faktorKeseimbangan(findNodeBST(uneven, "F")) == 1);
    assert(jumlahNodeTidakSeimbang(uneven) == 1);
    clearBST(uneven);
}

void testBSTDiagnosticsCacheMissAndMutationInvalidation() {
    NodeBST* root = nullptr;

    // Singleton case: sequential accessors must populate/reuse diagnostics
    // without requiring a sideways diagram call first.
    assert(insertNodeBST(root, makeInfo("M")));
    assert(tinggiPohonBST(root) == 1);
    assert(jumlahNodeBST(root) == 1);
    assert(jumlahNodeTidakSeimbang(root) == 0);

    // Insert invalidates the warm singleton cache. The tree becomes a
    // three-node left chain with height 3 and one unbalanced node.
    assert(insertNodeBST(root, makeInfo("F")));
    assert(insertNodeBST(root, makeInfo("C")));
    assert(tinggiPohonBST(root) == 3);
    assert(jumlahNodeBST(root) == 3);
    assert(jumlahNodeTidakSeimbang(root) == 1);

    // Delete also invalidates the cache; the remaining two-node tree
    // has height 2 and no node with |BF| > 1.
    assert(deleteNodeBST(root, "C"));
    assert(tinggiPohonBST(root) == 2);
    assert(jumlahNodeBST(root) == 2);
    assert(jumlahNodeTidakSeimbang(root) == 0);

    // Clear invalidates diagnostics and leaves the accessors with empty-tree
    // values, again without a sideways diagram call.
    clearBST(root);
    assert(root == nullptr);
    assert(tinggiPohonBST(root) == 0);
    assert(jumlahNodeBST(root) == 0);
    assert(jumlahNodeTidakSeimbang(root) == 0);
}

void testDemoAndAudit() {
    Application app;
    std::ostringstream output;
    assert(app.loadDemoData(output));
    assert(app.shipCount() == 3);
    assert(app.containerCount() == 6);
    assert(app.runIntegrityAudit(output));
}

std::string runInputSession(const std::string& input) {
    std::istringstream source(input);
    std::ostringstream output;
    std::streambuf* oldOutput = std::cout.rdbuf(output.rdbuf());
    {
        CinRedirect redirect(source);
        Application app;
        app.run();
    }
    std::cout.rdbuf(oldOutput);
    return output.str();
}

std::size_t countOccurrences(const std::string& text, const std::string& value) {
    std::size_t count = 0U;
    std::size_t position = 0U;
    while ((position = text.find(value, position)) != std::string::npos) {
        ++count;
        position += value.size();
    }
    return count;
}

std::string runExistingApplication(Application& app, const std::string& input) {
    std::istringstream source(input);
    std::ostringstream output;
    {
        CinRedirect inputRedirect(source);
        CoutRedirect outputRedirect(output);
        app.run();
    }
    return output.str();
}

void loadDemoForApplicationTest(Application& app) {
    std::ostringstream setupOutput;
    assert(app.loadDemoData(setupOutput));
}

void addUnloadedTestContainer(Application& app) {
    NodeBST*& registry = app.*access(ApplicationBstRootAccess{});
    const InfoBST info{
        "CSQU3054383", 20, 1.0, "PT Uji", StatusKontainer::TERDAFTAR, ""};
    assert(insertNodeBST(registry, info));
}

void testLoadRejectsParentAggregateMismatch(bool corruptWeight) {
    Application app;
    ListKapal& ships = app.*access(ApplicationShipListAccess{});
    NodeBST*& registry = app.*access(ApplicationBstRootAccess{});
    loadDemoForApplicationTest(app);
    addUnloadedTestContainer(app);

    ElmKapal* ship = findKapal(ships, "KPL-001");
    NodeBST* record = findNodeBST(registry, "CSQU3054383");
    assert(ship != nullptr && record != nullptr);
    ElmKontainer* const originalChild = ship->firstKontainer;
    const int originalTEU = corruptWeight ? ship->info.teuTerpakai : ship->info.teuTerpakai + 1;
    const double originalWeight = corruptWeight ? ship->info.totalBeratTon + 1.0 : ship->info.totalBeratTon;
    const StatusKontainer originalStatus = record->info.status;
    if (corruptWeight) {
        ship->info.totalBeratTon = originalWeight;
    } else {
        ship->info.teuTerpakai = originalTEU;
    }
    assert(mllVerifyAllOwnership(ships));
    assert(!app_detail::shipChildrenMatchAggregates(*ship));

    const std::string transcript = runExistingApplication(
        app, "2\n3\nKPL-001\nCSQU3054383\nMuatan uji\n0\n");
    assert(transcript.find("Pemuatan dibatalkan: preflight integritas ownership MLL") == std::string::npos);
    assert(transcript.find("Agregat TEU/berat kapal tujuan tidak sinkron dengan hasil traversal Child") !=
           std::string::npos);
    assert(ship->firstKontainer == originalChild);
    assert(ship->info.teuTerpakai == originalTEU);
    assert(ship->info.totalBeratTon == originalWeight);
    assert(record->info.status == originalStatus);
    assert(findNodeBST(registry, "CSQU3054383") == record);
}

void testUnloadRejectsParentAggregateMismatch(bool corruptWeight) {
    Application app;
    ListKapal& ships = app.*access(ApplicationShipListAccess{});
    NodeBST*& registry = app.*access(ApplicationBstRootAccess{});
    loadDemoForApplicationTest(app);

    ElmKapal* ship = findKapal(ships, "KPL-001");
    NodeBST* record = findNodeBST(registry, "MSKU1234565");
    assert(ship != nullptr && record != nullptr);
    ElmKontainer* const originalFirstChild = ship->firstKontainer;
    ElmKontainer* const targetChild = findKontainer(ship, "MSKU1234565");
    assert(targetChild != nullptr);
    const int originalTEU = corruptWeight ? ship->info.teuTerpakai : ship->info.teuTerpakai + 1;
    const double originalWeight = corruptWeight ? ship->info.totalBeratTon + 1.0 : ship->info.totalBeratTon;
    const StatusKontainer originalStatus = record->info.status;
    if (corruptWeight) {
        ship->info.totalBeratTon = originalWeight;
    } else {
        ship->info.teuTerpakai = originalTEU;
    }
    assert(mllVerifyAllOwnership(ships));
    assert(!app_detail::shipChildrenMatchAggregates(*ship));

    const std::string transcript = runExistingApplication(
        app, "2\n4\nKPL-001\nMSKU1234565\n0\n");
    assert(transcript.find("Agregat TEU/berat kapal asal tidak sinkron dengan hasil traversal Child") !=
           std::string::npos);
    assert(ship->firstKontainer == originalFirstChild);
    assert(findKontainer(ship, "MSKU1234565") == targetChild);
    assert(ship->info.teuTerpakai == originalTEU);
    assert(ship->info.totalBeratTon == originalWeight);
    assert(record->info.status == originalStatus);
    assert(findNodeBST(registry, "MSKU1234565") == record);
}

void testPermanentDeleteRejectsParentAggregateMismatch(bool corruptWeight) {
    Application app;
    ListKapal& ships = app.*access(ApplicationShipListAccess{});
    NodeBST*& registry = app.*access(ApplicationBstRootAccess{});
    loadDemoForApplicationTest(app);

    ElmKapal* ship = findKapal(ships, "KPL-001");
    NodeBST* record = findNodeBST(registry, "MSKU1234565");
    assert(ship != nullptr && record != nullptr);
    ElmKontainer* const originalFirstChild = ship->firstKontainer;
    ElmKontainer* const targetChild = findKontainer(ship, "MSKU1234565");
    assert(targetChild != nullptr);
    const int originalTEU = corruptWeight ? ship->info.teuTerpakai : ship->info.teuTerpakai + 1;
    const double originalWeight = corruptWeight ? ship->info.totalBeratTon + 1.0 : ship->info.totalBeratTon;
    const StatusKontainer originalStatus = record->info.status;
    if (corruptWeight) {
        ship->info.totalBeratTon = originalWeight;
    } else {
        ship->info.teuTerpakai = originalTEU;
    }
    assert(mllVerifyAllOwnership(ships));
    assert(!app_detail::shipChildrenMatchAggregates(*ship));

    const std::string transcript = runExistingApplication(
        app, "2\n11\nMSKU1234565\nY\n0\n");
    assert(transcript.find("agregat TEU/berat kapal tidak sinkron dengan seluruh Child") !=
           std::string::npos);
    assert(ship->firstKontainer == originalFirstChild);
    assert(findKontainer(ship, "MSKU1234565") == targetChild);
    assert(ship->info.teuTerpakai == originalTEU);
    assert(ship->info.totalBeratTon == originalWeight);
    assert(record->info.status == originalStatus);
    assert(findNodeBST(registry, "MSKU1234565") == record);
}

void testOwnershipPreflightRejectsAllContainerTransactions(int menuChoice, int corruptionKind) {
    Application app;
    ListKapal& ships = app.*access(ApplicationShipListAccess{});
    NodeBST*& registry = app.*access(ApplicationBstRootAccess{});
    loadDemoForApplicationTest(app);

    ElmKapal* ship = findKapal(ships, "KPL-001");
    assert(ship != nullptr && ship->firstKontainer != nullptr);
    ElmKontainer* const targetChild = ship->firstKontainer;
    const std::string number = targetChild->info.nomorKontainer;
    NodeBST* const record = findNodeBST(registry, number);
    assert(record != nullptr);

    ElmKapal* const originalFirst = ships.first;
    ElmKapal* const originalLast = ships.last;
    ElmKontainer* const originalFirstChild = ship->firstKontainer;
    ElmKontainer* const originalNext = targetChild->next;
    const ElmKapal* const originalOwnerShip = targetChild->ownerShip;
    const ListKapal* const originalOwnerList = ship->ownerList;
    const int originalTEU = ship->info.teuTerpakai;
    const double originalWeight = ship->info.totalBeratTon;
    const StatusKontainer originalStatus = record->info.status;

    if (corruptionKind == 0) {
        targetChild->ownerShip = nullptr;
    } else if (corruptionKind == 1) {
        ship->ownerList = nullptr;
    } else {
        targetChild->next = targetChild;
    }
    assert(!mllVerifyAllOwnership(ships));

    std::string input = "2\n";
    std::string expectedMessage;
    if (menuChoice == 3) {
        input += "3\nKPL-001\n" + number + "\nMuatan uji\n0\n";
        expectedMessage = "Pemuatan dibatalkan: preflight integritas ownership MLL gagal";
    } else if (menuChoice == 4) {
        input += "4\nKPL-001\n" + number + "\n0\n";
        expectedMessage = "Pembongkaran dibatalkan: preflight integritas ownership MLL gagal";
    } else {
        input += "11\n0\n";
        expectedMessage = "Penghapusan kontainer dibatalkan: preflight integritas ownership MLL gagal";
    }

    const std::string transcript = runExistingApplication(app, input);
    assert(transcript.find(expectedMessage) != std::string::npos);
    assert(ships.first == originalFirst);
    assert(ships.last == originalLast);
    assert(ship->firstKontainer == originalFirstChild);
    assert(ship->info.teuTerpakai == originalTEU);
    assert(ship->info.totalBeratTon == originalWeight);
    assert(record->info.status == originalStatus);
    assert(findNodeBST(registry, number) == record);

    targetChild->ownerShip = originalOwnerShip;
    ship->ownerList = originalOwnerList;
    targetChild->next = originalNext;
    assert(mllVerifyAllOwnership(ships));
    std::ostringstream auditOutput;
    assert(app.runIntegrityAudit(auditOutput));
}

void testPermanentDeleteRejectsGhostChildForNonLoadedStatus(StatusKontainer invalidStatus) {
    Application app;
    ListKapal& ships = app.*access(ApplicationShipListAccess{});
    NodeBST*& registry = app.*access(ApplicationBstRootAccess{});
    loadDemoForApplicationTest(app);

    ElmKapal* ship = findKapal(ships, "KPL-001");
    NodeBST* record = findNodeBST(registry, "MSKU1234565");
    assert(ship != nullptr && record != nullptr);
    ElmKontainer* const originalFirstChild = ship->firstKontainer;
    const int originalTEU = ship->info.teuTerpakai;
    const double originalWeight = ship->info.totalBeratTon;
    const StatusKontainer originalStatus = record->info.status;

    record->info.status = invalidStatus;
    assert(mllVerifyAllOwnership(ships));
    const StatusKontainer transactionStatus = record->info.status;
    const std::string transcript = runExistingApplication(
        app, "2\n11\nMSKU1234565\nY\n0\n");

    assert(transcript.find("ditemukan orphan/ghost Child aktif untuk status non-DIMUAT") !=
           std::string::npos);
    assert(ship->firstKontainer == originalFirstChild);
    assert(ship->info.teuTerpakai == originalTEU);
    assert(ship->info.totalBeratTon == originalWeight);
    assert(record->info.status == transactionStatus);
    assert(findNodeBST(registry, "MSKU1234565") == record);

    record->info.status = originalStatus;
    std::ostringstream auditOutput;
    assert(app.runIntegrityAudit(auditOutput));
}

void testPermanentDeleteZeroSnapWhenLastChildDeleted() {
    Application app;
    ListKapal& ships = app.*access(ApplicationShipListAccess{});
    NodeBST*& registry = app.*access(ApplicationBstRootAccess{});
    const std::string transcript = runExistingApplication(
        app,
        "2\n"
        "1\nKPL-DELETE-ZERO\nKapal Delete Zero\nIndonesia\n2\n"
        "2\nCSQU3054383\n20\n0.1\nPemilik Uji\n"
        "3\nKPL-DELETE-ZERO\nCSQU3054383\nMuatan uji\n"
        "11\nCSQU3054383\nY\n"
        "0\n");

    assert(transcript.find("Kontainer berhasil dihapus permanen dari MLL (bila aktif) dan BST.") !=
           std::string::npos);
    ElmKapal* ship = findKapal(ships, "KPL-DELETE-ZERO");
    assert(ship != nullptr);
    assert(ship->firstKontainer == nullptr);
    assert(ship->info.teuTerpakai == 0);
    assert(ship->info.totalBeratTon == 0.0);
    assert(!std::signbit(ship->info.totalBeratTon));
    assert(findNodeBST(registry, "CSQU3054383") == nullptr);
    std::ostringstream auditOutput;
    assert(app.runIntegrityAudit(auditOutput));
}

void testE2ECleanLoadUnloadAndAudit() {
    const std::string transcript = runInputSession(
        "2\n"
        "1\nKPL-FLOW\nKapal Flow\nIndonesia\n5\n"
        "2\nCSQU3054383\n20\n1.5\nPemilik Uji\n"
        "3\nKPL-FLOW\nCSQU3054383\nMuatan awal\n"
        "4\nKPL-FLOW\nCSQU3054383\n"
        "3\nKPL-FLOW\nCSQU3054383\nMuat ulang\n"
        "14\n"
        "0\n");
    assert(transcript.find("Pemuatan berhasil. Status BST menjadi DIMUAT.") != std::string::npos);
    assert(transcript.find("Pembongkaran berhasil. BST dipertahankan dengan status DIBONGKAR.") !=
           std::string::npos);
    assert(countOccurrences(transcript, "Pemuatan berhasil. Status BST menjadi DIMUAT.") == 2U);
    assert(transcript.find("Audit selesai: tidak ditemukan pelanggaran invariants.") != std::string::npos);
}

void testE2ECleanPermanentDeleteAndAudit() {
    const std::string transcript = runInputSession(
        "2\n"
        "1\nKPL-DELETE-CLEAN\nKapal Delete\nIndonesia\n5\n"
        "2\nCSQU3054383\n20\n1.5\nPemilik Uji\n"
        "3\nKPL-DELETE-CLEAN\nCSQU3054383\nMuatan uji\n"
        "11\nCSQU3054383\nY\n"
        "14\n"
        "0\n");
    assert(transcript.find("Kontainer berhasil dihapus permanen dari MLL (bila aktif) dan BST.") !=
           std::string::npos);
    assert(transcript.find("Audit selesai: tidak ditemukan pelanggaran invariants.") != std::string::npos);
}

void testE2EAggregateRecoveryAfterAtomicRejection() {
    Application app;
    ListKapal& ships = app.*access(ApplicationShipListAccess{});
    NodeBST*& registry = app.*access(ApplicationBstRootAccess{});
    loadDemoForApplicationTest(app);
    addUnloadedTestContainer(app);

    ElmKapal* ship = findKapal(ships, "KPL-001");
    NodeBST* record = findNodeBST(registry, "CSQU3054383");
    assert(ship != nullptr && record != nullptr);
    const int healthyTEU = ship->info.teuTerpakai;
    const double healthyWeight = ship->info.totalBeratTon;
    ElmKontainer* const originalChild = ship->firstKontainer;

    ship->info.totalBeratTon = healthyWeight + 0.5;
    const std::string rejected = runExistingApplication(
        app, "2\n3\nKPL-001\nCSQU3054383\nMuatan uji\n0\n");
    assert(rejected.find("Agregat TEU/berat kapal tujuan tidak sinkron dengan hasil traversal Child") !=
           std::string::npos);
    assert(ship->firstKontainer == originalChild);
    assert(ship->info.teuTerpakai == healthyTEU);
    assert(ship->info.totalBeratTon == healthyWeight + 0.5);
    assert(record->info.status == StatusKontainer::TERDAFTAR);

    ship->info.totalBeratTon = healthyWeight;
    const std::string recovered = runExistingApplication(
        app, "2\n3\nKPL-001\nCSQU3054383\nMuatan uji\n14\n0\n");
    assert(recovered.find("Pemuatan berhasil. Status BST menjadi DIMUAT.") != std::string::npos);
    assert(recovered.find("Audit selesai: tidak ditemukan pelanggaran invariants.") != std::string::npos);
    assert(record->info.status == StatusKontainer::DIMUAT);
    assert(hitungKapalDariKontainer(ships, "CSQU3054383") == 1);
    assert(app_detail::shipChildrenMatchAggregates(*ship));
}

void testE2EZeroSnapAfterAllChildrenUnloaded() {
    Application app;
    ListKapal& ships = app.*access(ApplicationShipListAccess{});
    const std::string firstSession = runExistingApplication(
        app,
        "2\n"
        "1\nKPL-ZERO-SNAP\nKapal Zero Snap\nIndonesia\n4\n"
        "2\nMSKU1234565\n20\n0.1\nPemilik Uji\n"
        "2\nCMAU1122332\n20\n0.2\nPemilik Uji\n"
        "3\nKPL-ZERO-SNAP\nMSKU1234565\nMuatan A\n"
        "3\nKPL-ZERO-SNAP\nCMAU1122332\nMuatan B\n"
        "4\nKPL-ZERO-SNAP\nMSKU1234565\n"
        "4\nKPL-ZERO-SNAP\nCMAU1122332\n"
        "0\n");
    assert(firstSession.find("Pembongkaran berhasil") != std::string::npos);

    ElmKapal* ship = findKapal(ships, "KPL-ZERO-SNAP");
    assert(ship != nullptr);
    assert(ship->firstKontainer == nullptr);
    assert(ship->info.teuTerpakai == 0);
    assert(ship->info.totalBeratTon == 0.0);
    assert(!std::signbit(ship->info.totalBeratTon));

    const std::string secondSession = runExistingApplication(
        app,
        "2\n"
        "3\nKPL-ZERO-SNAP\nMSKU1234565\nMuat ulang setelah zero-snap\n"
        "14\n"
        "0\n");
    assert(secondSession.find("Pemuatan berhasil. Status BST menjadi DIMUAT.") != std::string::npos);
    assert(secondSession.find("Audit selesai: tidak ditemukan pelanggaran invariants.") != std::string::npos);
}

void testReportsExcludeShipsWithInvalidAggregates() {
    Application app;
    ListKapal& ships = app.*access(ApplicationShipListAccess{});
    loadDemoForApplicationTest(app);

    ElmKapal* corruptShip = findKapal(ships, "KPL-001");
    assert(corruptShip != nullptr);
    const double originalWeight = corruptShip->info.totalBeratTon;
    corruptShip->info.totalBeratTon = originalWeight + 1.0;
    assert(mllVerifyAllOwnership(ships));
    assert(!app_detail::shipChildrenMatchAggregates(*corruptShip));

    const std::string transcript = runExistingApplication(app, "2\n7\n9\n13\n0\n");
    const std::size_t reportStart = transcript.find("LAPORAN 1 — KAPAL");
    const std::size_t ownerStart = transcript.find("LAPORAN 2 — PEMILIK", reportStart);
    assert(reportStart != std::string::npos && ownerStart != std::string::npos);
    const std::string heaviest = transcript.substr(reportStart, ownerStart - reportStart);
    assert(heaviest.find("KPL-003") != std::string::npos);
    assert(heaviest.find("- KPL-001 |") == std::string::npos);
    assert(heaviest.find("dikecualikan dari peringkat") != std::string::npos);

    const std::size_t countryStart = transcript.find("REKAP BERAT MUATAN AKTIF PER NEGARA ASAL KAPAL");
    const std::size_t statsStart = transcript.find("STATISTIK MLL-00", countryStart);
    assert(countryStart != std::string::npos && statsStart != std::string::npos);
    const std::string country = transcript.substr(countryStart, statsStart - countryStart);
    assert(country.find("Indonesia | Kapal: 1 | Berat aktif: 34.00 ton") != std::string::npos);
    assert(country.find("Indonesia | Kapal: 2") == std::string::npos);

    const std::string stats = transcript.substr(statsStart);
    assert(stats.find("Jumlah Parent/kapal       : 3") != std::string::npos);
    assert(stats.find("Kapal lolos validasi      : 2") != std::string::npos);
    assert(stats.find("Kapal dikecualikan        : 1") != std::string::npos);
    assert(stats.find("Jumlah Child aktif valid  : 4") != std::string::npos);
    assert(stats.find("Total TEU terpakai valid  : 6") != std::string::npos);
    assert(stats.find("Total berat aktif valid   : 51.50 ton") != std::string::npos);

    const std::size_t ownerStartInTranscript = transcript.find("LAPORAN 2 — PEMILIK", reportStart);
    const std::size_t ownerEnd = transcript.find("REKAP BERAT MUATAN AKTIF", ownerStartInTranscript);
    const std::string ownerReport = transcript.substr(ownerStartInTranscript, ownerEnd - ownerStartInTranscript);
    assert(ownerReport.find("PT Samudra | 3 kontainer") != std::string::npos);
    assert(ownerReport.find("PT Nusantara | 3 kontainer") != std::string::npos);

    corruptShip->info.totalBeratTon = originalWeight;
    corruptShip->ownerList = nullptr;
    const std::string invalidOwnership = runExistingApplication(app, "2\n7\n9\n13\n0\n");
    assert(countOccurrences(invalidOwnership, "struktur MLL gagal preflight ownership") == 3U);
    const std::size_t ownerReportStart = invalidOwnership.find("LAPORAN 2 — PEMILIK");
    assert(ownerReportStart != std::string::npos);
    assert(invalidOwnership.find("PT Samudra | 3 kontainer", ownerReportStart) != std::string::npos);

    corruptShip->ownerList = &ships;
    std::ostringstream auditOutput;
    assert(app.runIntegrityAudit(auditOutput));
}

void testCapacityAndDuplicateProtection() {
    const std::string transcript = runInputSession(
        "2\n"
        "1\nKPL-LOW\nKapal Kapasitas Rendah\nIndonesia\n1\n"
        "2\nCMAU1122332\n40\n18.0\nPemilik Uji\n"
        "3\nKPL-LOW\nCMAU1122332\nMuatan Uji\n"
        "2\nCMAU1122332\n40\n18.0\nPemilik Uji\n"
        "14\n"
        "0\n");
    assert(transcript.find("Kapasitas kapal tidak mencukupi") != std::string::npos);
    assert(transcript.find("nomor kontainer sudah ada di BST") != std::string::npos);
    assert(transcript.find("Audit selesai: tidak ditemukan pelanggaran invariants.") != std::string::npos);
}

void testAddShipRejectsHistoricalBstShipCodeReuse() {
    Application app;
    const std::string transcript = runExistingApplication(
        app,
        "2\n"
        "1\nKPL-REUSE\nKapal Lama\nIndonesia\n10\n"
        "2\nCSQU3054383\n20\n1.0\nPT Uji\n"
        "3\nKPL-REUSE\nCSQU3054383\nMuatan Uji\n"
        "12\nKPL-REUSE\nY\n"
        "1\nKPL-REUSE\nKapal Baru\nIndonesia\n10\n"
        "0\n");

    assert(transcript.find("Kapal dihapus. Metadata BST dipertahankan dengan status DIBONGKAR.") !=
           std::string::npos);
    assert(transcript.find(
               "Ditolak: kode kapal masih dirujuk oleh riwayat kontainer pada BST (kapal aktif/terakhir).") !=
           std::string::npos);
    assert(app.shipCount() == 0);

    NodeBST* root = app.*access(ApplicationBstRootAccess{});
    const NodeBST* record = findNodeBST(root, "CSQU3054383");
    assert(record != nullptr);
    assert(record->info.status == StatusKontainer::DIBONGKAR);
    assert(record->info.kodeKapal == "KPL-REUSE");
    assert(app_detail::bstReferencesShipCode(root, "KPL-REUSE"));

    std::ostringstream auditOutput;
    assert(app.runIntegrityAudit(auditOutput));
}

void testMenu5TrackContainer() {
    Application app;
    const std::string transcript = runExistingApplication(
        app,
        "2\n"
        "1\nKPL-TRACK\nKapal Tracking\nIndonesia\n5\n"
        "2\nCSQU3054383\n20\n1.0\nPT Tracking\n"
        "3\nKPL-TRACK\nCSQU3054383\nMuatan Tracking\n"
        "5\nCSQU3054383\n"
        "5\nTLLU2233440\n"
        "0\n");

    assert(transcript.find("HASIL TRACKING LOKAL") != std::string::npos);
    assert(transcript.find("Status lokal: DIMUAT") != std::string::npos);
    assert(transcript.find("Kapal       : KPL-TRACK") != std::string::npos);
    assert(transcript.find("Nomor tidak ditemukan pada registri BST lokal.") != std::string::npos);
    assert(app.shipCount() == 1);
    assert(app.containerCount() == 1);

    std::ostringstream auditOutput;
    assert(app.runIntegrityAudit(auditOutput));
}

void testMenu10BstOperations() {
    Application app;
    const std::string transcript = runExistingApplication(
        app,
        "2\n"
        "1\nKPL-BST\nKapal BST\nIndonesia\n5\n"
        "2\nCSQU3054383\n20\n1.0\nPT BST\n"
        "10\n"
        "1\n"
        "2\n"
        "3\n"
        "4\n"
        "5\n"
        "6\nCSQU3054383\n"
        "6\nTLLU2233440\n"
        "0\n"
        "0\n");

    assert(transcript.find("OPERASI BST") != std::string::npos);
    assert(transcript.find("Inorder:") != std::string::npos);
    assert(transcript.find("Preorder:") != std::string::npos);
    assert(transcript.find("Postorder:") != std::string::npos);
    assert(transcript.find("Minimum: CSQU3054383") != std::string::npos);
    assert(transcript.find("Maksimum: CSQU3054383") != std::string::npos);
    assert(transcript.find("Diagram sideways") != std::string::npos);
    assert(transcript.find("Jumlah node: 1") != std::string::npos);
    assert(transcript.find("Mode tetap BST biasa") != std::string::npos);
    assert(transcript.find("Nomor       : CSQU3054383") != std::string::npos);
    assert(transcript.find("Key tidak ditemukan.") != std::string::npos);

    std::ostringstream auditOutput;
    assert(app.runIntegrityAudit(auditOutput));
}

void testTransshipmentRejectsFullDestinationCapacity() {
    Application app;
    const std::string transcript = runExistingApplication(
        app,
        "2\n"
        "1\nKPL-SRC\nKapal Asal\nIndonesia\n2\n"
        "1\nKPL-DST\nKapal Tujuan\nIndonesia\n1\n"
        "2\nCSQU3054383\n20\n1.0\nPT Asal\n"
        "2\nMSKU1234565\n20\n2.0\nPT Tujuan\n"
        "3\nKPL-SRC\nCSQU3054383\nMuatan Asal\n"
        "3\nKPL-DST\nMSKU1234565\nMuatan Tujuan\n"
        "8\nKPL-SRC\nKPL-DST\nCSQU3054383\n"
        "0\n");

    assert(transcript.find("Kapasitas kapal tujuan tidak mencukupi.") != std::string::npos);
    assert(transcript.find("Transshipment berhasil.") == std::string::npos);
    assert(app.shipCount() == 2);
    assert(app.containerCount() == 2);

    ListKapal& ships = app.*access(ApplicationShipListAccess{});
    ElmKapal* source = findKapal(ships, "KPL-SRC");
    ElmKapal* destination = findKapal(ships, "KPL-DST");
    assert(source != nullptr && destination != nullptr);

    const ElmKontainer* sourceChild = findKontainer(source, "CSQU3054383");
    const ElmKontainer* destinationChild = findKontainer(destination, "MSKU1234565");
    assert(sourceChild != nullptr && destinationChild != nullptr);
    assert(sourceChild->ownerShip == source);
    assert(destinationChild->ownerShip == destination);
    assert(hitungKontainerDariKapal(source) == 1);
    assert(hitungKontainerDariKapal(destination) == 1);
    assert(source->info.teuTerpakai == 1);
    assert(destination->info.teuTerpakai == 1);
    assert(source->info.totalBeratTon == 1.0);
    assert(destination->info.totalBeratTon == 2.0);

    NodeBST* root = app.*access(ApplicationBstRootAccess{});
    const NodeBST* sourceRecord = findNodeBST(root, "CSQU3054383");
    const NodeBST* destinationRecord = findNodeBST(root, "MSKU1234565");
    assert(sourceRecord != nullptr && destinationRecord != nullptr);
    assert(sourceRecord->info.status == StatusKontainer::DIMUAT);
    assert(sourceRecord->info.kodeKapal == "KPL-SRC");
    assert(destinationRecord->info.status == StatusKontainer::DIMUAT);
    assert(destinationRecord->info.kodeKapal == "KPL-DST");

    std::ostringstream auditOutput;
    assert(app.runIntegrityAudit(auditOutput));
}

void testDemoTransactionSequence() {
    const std::string transcript = runInputSession(
        "1\n"
        "8\nKPL-001\nKPL-002\nCMAU1122332\n"
        "14\n"
        "4\nKPL-002\nCMAU1122332\n"
        "14\n"
        "11\nTGHU7654320\nY\n"
        "14\n"
        "12\nKPL-003\nY\n"
        "14\n"
        "0\n");
    assert(transcript.find("Transshipment berhasil") != std::string::npos);
    assert(transcript.find("Pembongkaran berhasil") != std::string::npos);
    assert(transcript.find("Kontainer berhasil dihapus permanen") != std::string::npos);
    assert(transcript.find("Kapal dihapus. Metadata BST dipertahankan") != std::string::npos);
    const std::string auditMessage = "Audit selesai: tidak ditemukan pelanggaran invariants.";
    assert(countOccurrences(transcript, auditMessage) == 4U);
}

void testInteractiveWorkflow() {
    std::istringstream source(
        "2\n"
        "1\nKPL-TEST\nKapal Uji\nIndonesia\n3\n"
        "2\nCSQU3054383\n20\n12.5\nPemilik Uji\n"
        "3\nKPL-TEST\nCSQU3054383\nMuatan Uji\n"
        "14\n"
        "4\nKPL-TEST\nCSQU3054383\n"
        "14\n"
        "0\n");
    std::ostringstream output;
    std::streambuf* oldOutput = std::cout.rdbuf(output.rdbuf());
    {
        CinRedirect redirect(source);
        Application app;
        app.run();
    }
    std::cout.rdbuf(oldOutput);
    const std::string transcript = output.str();
    assert(transcript.find("Pemuatan berhasil") != std::string::npos);
    assert(transcript.find("Pembongkaran berhasil") != std::string::npos);
    const std::string auditMessage = "Audit selesai: tidak ditemukan pelanggaran invariants.";
    const std::size_t firstAudit = transcript.find(auditMessage);
    assert(firstAudit != std::string::npos);
    assert(transcript.find(auditMessage, firstAudit + auditMessage.size()) != std::string::npos);

}

void testWeightPrecisionRegression() {
    const std::string transcript = runInputSession(
        "2\n"
        "1\nKPL-PRECISION\nKapal Presisi\nIndonesia\n4\n"
        "2\nCSQU3054383\n20\n0.1\nPemilik Uji\n"
        "2\nMSKU1234565\n20\n0.2\nPemilik Uji\n"
        "3\nKPL-PRECISION\nCSQU3054383\nMuatan A\n"
        "3\nKPL-PRECISION\nMSKU1234565\nMuatan B\n"
        "14\n"
        "6\n"
        "4\nKPL-PRECISION\nCSQU3054383\n"
        "14\n"
        "6\n"
        "13\n"
        "0\n");

    assert(transcript.find("Pemuatan berhasil") != std::string::npos);
    assert(transcript.find("| Berat aktif: 0.30 ton") != std::string::npos);
    assert(transcript.find("Pembongkaran berhasil") != std::string::npos);
    assert(transcript.find("| Berat aktif: 0.20 ton") != std::string::npos);
    const std::string auditMessage = "Audit selesai: tidak ditemukan pelanggaran invariants.";
    assert(countOccurrences(transcript, auditMessage) == 2U);
}



void testMLLVerifyAllOwnership() {
    ListKapal list{};
    createListKapal(list);

    ElmKapal* first = createElmKapal(
        InfoKapal{"KPL-VERIFY-A", "Kapal A", "Indonesia", 5, 0, 0.0});
    ElmKapal* second = createElmKapal(
        InfoKapal{"KPL-VERIFY-B", "Kapal B", "Indonesia", 5, 0, 0.0});
    assert(first != nullptr && second != nullptr);
    assert(insertLastKapal(list, first));
    assert(insertLastKapal(list, second));

    ElmKontainer* childA = createElmKontainer(
        InfoKontainer{"MSKU1234565", 20, "A", 10.0, "Pemilik"});
    ElmKontainer* childB = createElmKontainer(
        InfoKontainer{"CMAU1122332", 20, "B", 10.0, "Pemilik"});
    assert(childA != nullptr && childB != nullptr);
    assert(insertFirstKontainer(list, first, childA));
    assert(insertFirstKontainer(list, second, childB));
    assert(mllVerifyAllOwnership(list));

    first->ownerList = nullptr;
    assert(!mllVerifyAllOwnership(list));
    first->ownerList = &list;
    assert(mllVerifyAllOwnership(list));

    childA->ownerShip = second;
    assert(!mllVerifyAllOwnership(list));
    childA->ownerShip = first;
    assert(mllVerifyAllOwnership(list));

    childB->next = childB;
    assert(!mllVerifyAllOwnership(list));
    childB->next = nullptr;
    assert(mllVerifyAllOwnership(list));

    second->next = first;
    assert(!mllVerifyAllOwnership(list));
    second->next = nullptr;
    assert(mllVerifyAllOwnership(list));

    // The endpoint marker must identify the actual terminal Parent.
    assert(list.last == second);
    list.last = first;
    assert(!mllVerifyAllOwnership(list));
    list.last = nullptr;
    assert(!mllVerifyAllOwnership(list));
    list.last = second;
    assert(mllVerifyAllOwnership(list));

    clearListKapal(list);
}

void testApplicationPreflightRejectsCorruptOwnershipAtomically() {
    Application app;
    ListKapal& appShips = app.*access(ApplicationShipListAccess{});
    NodeBST*& appRegistry = app.*access(ApplicationBstRootAccess{});
    std::ostringstream setupOutput;
    assert(app.loadDemoData(setupOutput));

    ElmKapal* source = findKapal(appShips, "KPL-001");
    ElmKapal* destination = findKapal(appShips, "KPL-002");
    ElmKapal* unrelated = findKapal(appShips, "KPL-003");
    assert(source != nullptr && destination != nullptr && unrelated != nullptr);
    assert(source->firstKontainer != nullptr && destination->firstKontainer != nullptr);
    assert(unrelated->firstKontainer != nullptr);

    ElmKapal* const originalFirst = appShips.first;
    ElmKapal* const originalLast = appShips.last;
    ElmKapal* const originalSourceNext = source->next;
    ElmKapal* const originalDestinationNext = destination->next;
    ElmKontainer* const originalSourceChild = source->firstKontainer;
    ElmKontainer* const originalDestinationChild = destination->firstKontainer;
    ElmKontainer* const unrelatedChild = unrelated->firstKontainer;
    const int sourceTEU = source->info.teuTerpakai;
    const int destinationTEU = destination->info.teuTerpakai;
    const double sourceWeight = source->info.totalBeratTon;
    const double destinationWeight = destination->info.totalBeratTon;
    const int unrelatedTEU = unrelated->info.teuTerpakai;
    const double unrelatedWeight = unrelated->info.totalBeratTon;
    NodeBST* const registryRecord = findNodeBST(appRegistry, "MSKU1234565");
    assert(registryRecord != nullptr);
    const StatusKontainer originalStatus = registryRecord->info.status;
    const std::string originalRegistryShip = registryRecord->info.kodeKapal;

    // Corruption on a non-participating ship must stop both operations before mutation.
    unrelatedChild->ownerShip = nullptr;
    assert(!mllVerifyAllOwnership(appShips));

    // Run both operations through the public console API. The preflight must
    // reject before either operation asks for transaction/deletion input.
    std::istringstream input("2\n8\n12\n0\n");
    std::ostringstream transcript;
    {
        CinRedirect inputRedirect(input);
        CoutRedirect outputRedirect(transcript);
        app.run();
    }

    assert(transcript.str().find("Transshipment dibatalkan: preflight integritas ownership MLL gagal") !=
           std::string::npos);
    assert(transcript.str().find("Penghapusan kapal dibatalkan: preflight integritas ownership MLL gagal") !=
           std::string::npos);

    assert(appShips.first == originalFirst);
    assert(appShips.last == originalLast);
    assert(source->next == originalSourceNext);
    assert(destination->next == originalDestinationNext);
    assert(source->firstKontainer == originalSourceChild);
    assert(destination->firstKontainer == originalDestinationChild);
    assert(unrelated->firstKontainer == unrelatedChild);
    assert(source->info.teuTerpakai == sourceTEU);
    assert(destination->info.teuTerpakai == destinationTEU);
    assert(unrelated->info.teuTerpakai == unrelatedTEU);
    assert(source->info.totalBeratTon == sourceWeight);
    assert(destination->info.totalBeratTon == destinationWeight);
    assert(unrelated->info.totalBeratTon == unrelatedWeight);
    assert(registryRecord->info.status == originalStatus);
    assert(registryRecord->info.kodeKapal == originalRegistryShip);

    unrelatedChild->ownerShip = unrelated;
    assert(mllVerifyAllOwnership(appShips));
}

void testBSTSidewaysDiagnosticsOutputAndMetrics() {
    NodeBST* empty = nullptr;
    std::ostringstream output;
    {
        CoutRedirect outputRedirect(output);
        const BstDiagnostics diagnostics = bstPrintSidewaysWithAnalysis(empty);
        assert(diagnostics.nodeCount == 0);
        assert(diagnostics.height == 0);
        assert(diagnostics.unbalancedNodeCount == 0);
        assert(output.str().empty());

        NodeBST* balanced = nullptr;
        const std::string balancedKeys[] = {"M", "F", "T", "C", "H", "P", "W"};
        for (const std::string& key : balancedKeys) {
            assert(insertNodeBST(balanced, makeInfo(key)));
        }
        output.str("");
        output.clear();
        const BstDiagnostics balancedMetrics = bstPrintSidewaysWithAnalysis(balanced);
        assert(balancedMetrics.nodeCount == 7);
        assert(balancedMetrics.height == 3);
        assert(balancedMetrics.unbalancedNodeCount == 0);
        assert(output.str() ==
               "        W (BF=0)\n"
               "    T (BF=0)\n"
               "        P (BF=0)\n"
               "M (BF=0)\n"
               "        H (BF=0)\n"
               "    F (BF=0)\n"
               "        C (BF=0)\n");
        clearBST(balanced);

        NodeBST* uneven = nullptr;
        const std::string unevenKeys[] = {"M", "F", "T", "C", "H", "A"};
        for (const std::string& key : unevenKeys) {
            assert(insertNodeBST(uneven, makeInfo(key)));
        }
        output.str("");
        output.clear();
        const BstDiagnostics unevenMetrics = bstPrintSidewaysWithAnalysis(uneven);
        assert(unevenMetrics.nodeCount == 6);
        assert(unevenMetrics.height == 4);
        assert(unevenMetrics.unbalancedNodeCount == 1);
        assert(output.str() ==
               "    T (BF=0)\n"
               "M (BF=2)\n"
               "        H (BF=0)\n"
               "    F (BF=1)\n"
               "        C (BF=1)\n"
               "            A (BF=0)\n");
        clearBST(uneven);
    }
}

void testMLLOwnershipAndCycleGuards() {
    ListKapal list{};
    ListKapal otherList{};
    createListKapal(list);
    createListKapal(otherList);

    ElmKapal* first = createElmKapal(InfoKapal{"KPL-OWN-A", "Kapal A", "Indonesia", 5, 0, 0.0});
    ElmKapal* second = createElmKapal(InfoKapal{"KPL-OWN-B", "Kapal B", "Indonesia", 5, 0, 0.0});
    ElmKapal* other = createElmKapal(InfoKapal{"KPL-OWN-C", "Kapal C", "Indonesia", 5, 0, 0.0});
    assert(first != nullptr && second != nullptr && other != nullptr);
    assert(insertLastKapal(list, first));
    assert(insertLastKapal(list, second));
    assert(insertLastKapal(otherList, other));
    assert(!insertLastKapal(list, first));
    assert(!insertLastKapal(otherList, first));

    ElmKontainer* child = createElmKontainer(
        InfoKontainer{"MSKU1234565", 20, "Muatan", 0.00002, "Pemilik"});
    assert(child != nullptr);
    assert(insertFirstKontainer(list, first, child));
    assert(!insertFirstKontainer(list, second, child));
    assert(!insertFirstKontainer(otherList, other, child));

    assert(!mllHasParentCycle(list));
    assert(!mllHasChildCycle(first));

    child->next = child;
    assert(mllHasChildCycle(first));
    ElmKontainer* rejectedChild = createElmKontainer(
        InfoKontainer{"CMAU1122332", 20, "Muatan", 0.00003, "Pemilik"});
    assert(rejectedChild != nullptr);
    assert(!insertFirstKontainer(list, second, rejectedChild));
    child->next = nullptr;
    delete rejectedChild;

    second->next = first;
    assert(mllHasParentCycle(list));
    ElmKapal* rejectedParent = createElmKapal(
        InfoKapal{"KPL-OWN-D", "Kapal D", "Indonesia", 5, 0, 0.0});
    assert(rejectedParent != nullptr);
    assert(!insertLastKapal(list, rejectedParent));
    second->next = nullptr;
    delete rejectedParent;

    ElmKontainer* detached = detachKontainer(first, "MSKU1234565");
    assert(detached == child);
    assert(detached->ownerShip == nullptr);
    assert(insertFirstKontainer(list, second, detached));
    assert(second->firstKontainer == detached);

    clearListKapal(list);
    clearListKapal(otherList);
}

void testShipAggregateValidationHelpers() {
    ListKapal list{};
    createListKapal(list);
    ElmKapal* ship = createElmKapal(
        InfoKapal{"KPL-AGG", "Kapal Agregat", "Indonesia", 3, 3, 0.00005});
    assert(ship != nullptr && insertLastKapal(list, ship));

    ElmKontainer* small = createElmKontainer(
        InfoKontainer{"MSKU1234565", 20, "A", 0.00002, "Pemilik"});
    ElmKontainer* large = createElmKontainer(
        InfoKontainer{"CMAU1122332", 40, "B", 0.00003, "Pemilik"});
    assert(small != nullptr && large != nullptr);
    assert(insertFirstKontainer(list, ship, small));
    assert(insertFirstKontainer(list, ship, large));
    assert(app_detail::shipChildrenMatchAggregates(*ship));

    assert(!app_detail::relativeWeightEqual(1e-50, 2e-50));
    assert(app_detail::relativeWeightEqual(1e-50, 1e-50));
    assert(!app_detail::relativeWeightEqual(1.0, std::numeric_limits<double>::infinity()));
    assert(!app_detail::relativeWeightEqual(
        std::numeric_limits<double>::quiet_NaN(),
        std::numeric_limits<double>::quiet_NaN()));

    const double validWeight = ship->info.totalBeratTon;
    ship->info.totalBeratTon = std::numeric_limits<double>::infinity();
    assert(!app_detail::shipChildrenMatchAggregates(*ship));
    ship->info.totalBeratTon = -std::numeric_limits<double>::infinity();
    assert(!app_detail::shipChildrenMatchAggregates(*ship));
    ship->info.totalBeratTon = std::numeric_limits<double>::quiet_NaN();
    assert(!app_detail::shipChildrenMatchAggregates(*ship));
    ship->info.totalBeratTon = -validWeight;
    assert(!app_detail::shipChildrenMatchAggregates(*ship));
    ship->info.totalBeratTon = validWeight;

    ship->info.teuTerpakai = 2;
    assert(!app_detail::shipChildrenMatchAggregates(*ship));
    ship->info.teuTerpakai = 3;
    ship->info.kapasitasTEU = 2;
    assert(!app_detail::shipChildrenMatchAggregates(*ship));
    ship->info.kapasitasTEU = 3;

    small->next = large;
    assert(!app_detail::shipChildrenMatchAggregates(*ship));
    small->next = nullptr;

    assert(app_detail::shipChildrenMatchAggregates(*ship));
    clearListKapal(list);
}

void testTransshipmentChecksBothShipAggregates() {
    ListKapal list{};
    createListKapal(list);

    ElmKapal* source = createElmKapal(
        InfoKapal{"KPL-TRANS-SOURCE", "Kapal Asal", "Indonesia", 5, 2, 20.0});
    ElmKapal* destination = createElmKapal(
        InfoKapal{"KPL-TRANS-DEST", "Kapal Tujuan", "Indonesia", 5, 1, 10.0});
    assert(source != nullptr && destination != nullptr);
    assert(insertLastKapal(list, source));
    assert(insertLastKapal(list, destination));

    ElmKontainer* sourceChild = createElmKontainer(
        InfoKontainer{"MSKU1234565", 40, "Muatan asal", 20.0, "Pemilik Asal"});
    ElmKontainer* destinationChild = createElmKontainer(
        InfoKontainer{"CMAU1122332", 20, "Muatan tujuan", 10.0, "Pemilik Tujuan"});
    assert(sourceChild != nullptr && destinationChild != nullptr);
    assert(insertFirstKontainer(list, source, sourceChild));
    assert(insertFirstKontainer(list, destination, destinationChild));

    assert(app_detail::shipChildrenMatchAggregates(*source));
    assert(app_detail::shipChildrenMatchAggregates(*destination));

    source->info.totalBeratTon = 19.0;
    assert(!app_detail::shipChildrenMatchAggregates(*source));
    source->info.totalBeratTon = 20.0;
    assert(app_detail::shipChildrenMatchAggregates(*source));

    destination->info.teuTerpakai = 0;
    assert(!app_detail::shipChildrenMatchAggregates(*destination));
    destination->info.teuTerpakai = 1;
    destination->info.totalBeratTon = 9.5;
    assert(!app_detail::shipChildrenMatchAggregates(*destination));
    destination->info.totalBeratTon = 10.0;
    assert(app_detail::shipChildrenMatchAggregates(*destination));

    clearListKapal(list);
}

void testAdaptiveWeightFormatterAndHeaviestReport() {
    assert(formatBeratTon(0.0) == "0.00");
    assert(formatBeratTon(0.30) == "0.30");
    assert(formatBeratTon(0.00002) == "2e-05");
    assert(formatBeratTon(1e-50) == "1e-50");

    const std::string transcript = runInputSession(
        "2\n"
        "1\nKPL-LOW\nKapal Ringan\nIndonesia\n5\n"
        "1\nKPL-HIGH\nKapal Berat\nIndonesia\n5\n"
        "2\nMSKU1234565\n20\n0.00002\nPemilik A\n"
        "3\nKPL-LOW\nMSKU1234565\nMuatan A\n"
        "2\nCMAU1122332\n20\n0.00003\nPemilik B\n"
        "3\nKPL-HIGH\nCMAU1122332\nMuatan B\n"
        "7\n"
        "0\n");
    const std::size_t reportStart = transcript.find("LAPORAN 1 — KAPAL");
    const std::size_t reportEnd = transcript.find("LAPORAN 2 — PEMILIK", reportStart);
    assert(reportStart != std::string::npos && reportEnd != std::string::npos);
    const std::string heaviestReport = transcript.substr(reportStart, reportEnd - reportStart);
    assert(heaviestReport.find("KPL-HIGH | Kapal Berat | 3e-05 ton") != std::string::npos);
    assert(heaviestReport.find("KPL-LOW") == std::string::npos);
    assert(heaviestReport.find("0.00 ton") == std::string::npos);
}

int isoLetterValueForTest(char target) {
    int currentValue = 10;
    for (char letter = 'A'; letter <= 'Z'; ++letter) {
        if (currentValue % 11 == 0) {
            ++currentValue;
        }
        if (letter == target) {
            return currentValue;
        }
        ++currentValue;
    }
    return -1;
}

std::string makeContainerNumberForTest(unsigned int serial) {
    std::string digits = std::to_string(serial);
    while (digits.size() < 6U) {
        digits.insert(digits.begin(), '0');
    }
    const std::string firstTen = "MSKU" + digits;
    int weightedSum = 0;
    int weight = 1;
    for (char character : firstTen) {
        const int value = (character >= 'A' && character <= 'Z')
                              ? isoLetterValueForTest(character)
                              : character - '0';
        weightedSum += value * weight;
        weight *= 2;
    }
    int checkDigit = weightedSum % 11;
    if (checkDigit == 10) {
        checkDigit = 0;
    }
    return firstTen + static_cast<char>('0' + checkDigit);
}

void testTinyPositiveResidualAfterUnload() {
    const std::string transcript = runInputSession(
        "2\n"
        "1\nKPL-TINY\nKapal Uji\nIndonesia\n2\n"
        "2\nMSKU1234565\n20\n0.00002\nPemilik Uji\n"
        "3\nKPL-TINY\nMSKU1234565\nMuatan A\n"
        "2\nCMAU1122332\n20\n0.00003\nPemilik Uji\n"
        "3\nKPL-TINY\nCMAU1122332\nMuatan B\n"
        "4\nKPL-TINY\nMSKU1234565\n"
        "14\n"
        "0\n");
    assert(transcript.find("Pembongkaran berhasil") != std::string::npos);
    assert(transcript.find("Audit selesai: tidak ditemukan pelanggaran invariants.") != std::string::npos);
}

void testTinyPositiveResidualAfterTransshipment() {
    const std::string transcript = runInputSession(
        "2\n"
        "1\nKPL-SOURCE\nKapal Asal\nIndonesia\n2\n"
        "1\nKPL-DEST\nKapal Tujuan\nIndonesia\n2\n"
        "2\nMSKU1234565\n20\n0.00002\nPemilik Uji\n"
        "3\nKPL-SOURCE\nMSKU1234565\nMuatan A\n"
        "2\nCMAU1122332\n20\n0.00003\nPemilik Uji\n"
        "3\nKPL-SOURCE\nCMAU1122332\nMuatan B\n"
        "8\nKPL-SOURCE\nKPL-DEST\nMSKU1234565\n"
        "14\n"
        "0\n");
    assert(transcript.find("Transshipment berhasil") != std::string::npos);
    assert(transcript.find("Audit selesai: tidak ditemukan pelanggaran invariants.") != std::string::npos);
}

void testTransshipmentLeavesNoFloatingResidue() {
    Application app;
    const std::string transcript = runExistingApplication(
        app,
        "2\n"
        "1\nKPL-001\nKapal Asal\nIndonesia\n10\n"
        "1\nKPL-002\nKapal Tujuan\nIndonesia\n10\n"
        "2\nCSQU3054383\n20\n0.1\nPemilik Uji\n"
        "2\nMSKU1234565\n20\n0.2\nPemilik Uji\n"
        "2\nCMAU1122332\n20\n0.3\nPemilik Uji\n"
        "3\nKPL-001\nCSQU3054383\nMuatan A\n"
        "3\nKPL-001\nMSKU1234565\nMuatan B\n"
        "3\nKPL-001\nCMAU1122332\nMuatan C\n"
        "8\nKPL-001\nKPL-002\nCSQU3054383\n"
        "8\nKPL-001\nKPL-002\nMSKU1234565\n"
        "8\nKPL-001\nKPL-002\nCMAU1122332\n"
        "0\n");

    assert(countOccurrences(transcript, "Pemuatan berhasil. Status BST menjadi DIMUAT.") == 3U);
    assert(countOccurrences(
               transcript,
               "Transshipment berhasil. Status tetap DIMUAT; Child berpindah ke kapal tujuan.") == 3U);

    std::ostringstream auditOutput;
    assert(app.runIntegrityAudit(auditOutput));

    ListKapal& ships = app.*access(ApplicationShipListAccess{});
    const ElmKapal* source = findKapal(ships, "KPL-001");
    const ElmKapal* destination = findKapal(ships, "KPL-002");
    assert(source != nullptr && destination != nullptr);

    // The last transfer leaves the source exactly empty, not near zero.
    assert(source->firstKontainer == nullptr);
    assert(source->info.teuTerpakai == 0);
    assert(source->info.totalBeratTon == 0.0);

    // The destination aggregate must be bit-for-bit equal to the Child traversal sum.
    int expectedTEU = 0;
    double expectedWeight = 0.0;
    const ElmKontainer* child = destination->firstKontainer;
    while (child != nullptr) {
        expectedTEU += kebutuhanTEU(child->info.ukuranKaki);
        expectedWeight += child->info.beratTon;
        child = child->next;
    }
    assert(expectedTEU == 3);
    assert(expectedWeight > 0.0);
    assert(destination->info.teuTerpakai == expectedTEU);
    assert(destination->info.totalBeratTon == expectedWeight);
}

void testTinyPositiveResidualAfterPermanentDelete() {
    const std::string transcript = runInputSession(
        "2\n"
        "1\nKPL-DELETE\nKapal Uji\nIndonesia\n2\n"
        "2\nMSKU1234565\n20\n0.00002\nPemilik Uji\n"
        "3\nKPL-DELETE\nMSKU1234565\nMuatan A\n"
        "2\nCMAU1122332\n20\n0.00003\nPemilik Uji\n"
        "3\nKPL-DELETE\nCMAU1122332\nMuatan B\n"
        "11\nMSKU1234565\nY\n"
        "14\n"
        "0\n");
    assert(transcript.find("Kontainer berhasil dihapus permanen") != std::string::npos);
    assert(transcript.find("Audit selesai: tidak ditemukan pelanggaran invariants.") != std::string::npos);
}

void testManyDecimalWeightAggregates() {
    std::ostringstream input;
    input << "2\n"
          << "1\nKPL-MANY\nKapal Uji\nIndonesia\n500\n";
    for (unsigned int index = 0; index < 500U; ++index) {
        const std::string number = makeContainerNumberForTest(index);
        input << "2\n" << number << "\n20\n0.1\nPemilik Uji\n"
              << "3\nKPL-MANY\n" << number << "\nMuatan Uji\n";
    }
    input << "14\n0\n";
    const std::string transcript = runInputSession(input.str());
    assert(countOccurrences(transcript, "Pemuatan berhasil. Status BST menjadi DIMUAT.") == 500U);
    assert(transcript.find("Audit selesai: tidak ditemukan pelanggaran invariants.") != std::string::npos);
}

}

int main() {
    testValidation();
    testBoundedInput();
    testNumericInput();
    testSmallPositiveDoubleInput();
    testBST();
    testMLL();
    testDeleteKapalPrimitive();
    testMLLOwnershipAndCycleGuards();
    testMLLVerifyAllOwnership();
    testApplicationPreflightRejectsCorruptOwnershipAtomically();
    testShipAggregateValidationHelpers();
    testTransshipmentChecksBothShipAggregates();
    testAdaptiveWeightFormatterAndHeaviestReport();
    testAsciiWhitespaceNormalizationHelper();
    testUnbalancedDiagnostics();
    testBSTDiagnosticMetrics();
    testBSTDiagnosticsCacheMissAndMutationInvalidation();
    testBSTSidewaysDiagnosticsOutputAndMetrics();
    testDemoAndAudit();
    testInteractiveWorkflow();
    testLoadRejectsParentAggregateMismatch(true);
    testLoadRejectsParentAggregateMismatch(false);
    testUnloadRejectsParentAggregateMismatch(true);
    testUnloadRejectsParentAggregateMismatch(false);
    testPermanentDeleteRejectsParentAggregateMismatch(true);
    testPermanentDeleteRejectsParentAggregateMismatch(false);
    const int transactionMenus[] = {3, 4, 11};
    for (int menuChoice : transactionMenus) {
        for (int corruptionKind = 0; corruptionKind < 3; ++corruptionKind) {
            testOwnershipPreflightRejectsAllContainerTransactions(menuChoice, corruptionKind);
        }
    }
    testPermanentDeleteRejectsGhostChildForNonLoadedStatus(StatusKontainer::TERDAFTAR);
    testPermanentDeleteRejectsGhostChildForNonLoadedStatus(StatusKontainer::DIBONGKAR);
    testPermanentDeleteZeroSnapWhenLastChildDeleted();
    testE2ECleanLoadUnloadAndAudit();
    testE2ECleanPermanentDeleteAndAudit();
    testE2EAggregateRecoveryAfterAtomicRejection();
    testE2EZeroSnapAfterAllChildrenUnloaded();
    testReportsExcludeShipsWithInvalidAggregates();
    testCapacityAndDuplicateProtection();
    testAddShipRejectsHistoricalBstShipCodeReuse();
    testMenu5TrackContainer();
    testMenu10BstOperations();
    testTransshipmentRejectsFullDestinationCapacity();
    testDemoTransactionSequence();
    testWeightPrecisionRegression();
    testTinyPositiveResidualAfterUnload();
    testTinyPositiveResidualAfterTransshipment();
    testTransshipmentLeavesNoFloatingResidue();
    testTinyPositiveResidualAfterPermanentDelete();
    testManyDecimalWeightAggregates();
    testCaseInsensitiveOwnerAndCountryGrouping();
    testContainerSizeRejectedBeforeOtherDetails();
    testExternalReferenceMenuIsSeparate();
    std::cout << "ALL SELF-TESTS PASSED\n";
    return 0;
}
