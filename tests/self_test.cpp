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
std::string runExistingApplicationSession(Application& app, const std::string& input);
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

std::string runExistingApplicationSession(Application& app, const std::string& input) {
    std::istringstream source(input);
    std::ostringstream output;
    {
        CinRedirect inputRedirect(source);
        CoutRedirect outputRedirect(output);
        app.run();
    }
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

void prepareAggregatePreflightApplication(Application& app, bool active,
                                          ElmKapal*& ship, ElmKontainer*& child,
                                          NodeBST*& record) {
    ListKapal& ships = app.*access(ApplicationShipListAccess{});
    NodeBST*& registry = app.*access(ApplicationBstRootAccess{});

    ship = createElmKapal(
        InfoKapal{"KPL-AGG-PREFLIGHT", "Kapal Uji", "Indonesia", 5, 0, 0.0});
    assert(ship != nullptr);
    assert(insertLastKapal(ships, ship));

    child = nullptr;
    if (active) {
        child = createElmKontainer(
            InfoKontainer{"MSKU1234565", 20, "Muatan Uji", 10.0, "Pemilik Uji"});
        assert(child != nullptr);
        assert(insertFirstKontainer(ships, ship, child));
        ship->info.teuTerpakai = 1;
        ship->info.totalBeratTon = 10.0;
    }

    const InfoBST info{"MSKU1234565", 20, 10.0, "Pemilik Uji",
                       active ? StatusKontainer::DIMUAT : StatusKontainer::TERDAFTAR,
                       active ? "KPL-AGG-PREFLIGHT" : ""};
    assert(insertNodeBST(registry, info));
    record = findNodeBST(registry, "MSKU1234565");
    assert(record != nullptr);
}

void testLoadRejectsCorruptShipAggregateAtomically() {
    Application app;
    ElmKapal* ship = nullptr;
    ElmKontainer* child = nullptr;
    NodeBST* record = nullptr;
    prepareAggregatePreflightApplication(app, false, ship, child, record);

    // Simulate stale TEU and weight counters with an empty active Child chain.
    ship->info.teuTerpakai = 1;
    ship->info.totalBeratTon = 10.0;
    const int originalTEU = ship->info.teuTerpakai;
    const double originalWeight = ship->info.totalBeratTon;

    const std::string transcript = runExistingApplicationSession(
        app, "2\\n3\\nKPL-AGG-PREFLIGHT\\nMSKU1234565\\nMuatan Baru\\n0\\n");

    assert(transcript.find("Agregat TEU/berat kapal tidak cocok dengan traversal Child aktif") !=
           std::string::npos);
    assert(ship->firstKontainer == nullptr);
    assert(ship->info.teuTerpakai == originalTEU);
    assert(ship->info.totalBeratTon == originalWeight);
    assert(record->info.status == StatusKontainer::TERDAFTAR);
    assert(record->info.kodeKapal.empty());
    assert(child == nullptr);
}

void testUnloadRejectsCorruptShipAggregateAtomically() {
    Application app;
    ElmKapal* ship = nullptr;
    ElmKontainer* child = nullptr;
    NodeBST* record = nullptr;
    prepareAggregatePreflightApplication(app, true, ship, child, record);

    // TEU remains correct, but the stored weight no longer matches the full Child sum.
    ship->info.totalBeratTon = 11.0;
    const int originalTEU = ship->info.teuTerpakai;
    const double originalWeight = ship->info.totalBeratTon;
    ElmKontainer* const originalFirstChild = ship->firstKontainer;

    const std::string transcript = runExistingApplicationSession(
        app, "2\\n4\\nKPL-AGG-PREFLIGHT\\nMSKU1234565\\n0\\n");

    assert(transcript.find("Agregat TEU/berat kapal tidak cocok dengan traversal Child aktif") !=
           std::string::npos);
    assert(ship->firstKontainer == originalFirstChild);
    assert(ship->firstKontainer == child);
    assert(child->ownerShip == ship);
    assert(child->next == nullptr);
    assert(ship->info.teuTerpakai == originalTEU);
    assert(ship->info.totalBeratTon == originalWeight);
    assert(record->info.status == StatusKontainer::DIMUAT);
    assert(record->info.kodeKapal == "KPL-AGG-PREFLIGHT");
}

void testPermanentDeleteRejectsCorruptShipAggregateAtomically() {
    Application app;
    ElmKapal* ship = nullptr;
    ElmKontainer* child = nullptr;
    NodeBST* record = nullptr;
    prepareAggregatePreflightApplication(app, true, ship, child, record);

    // The Child chain is valid, but the stored TEU count is too large.
    ship->info.teuTerpakai = 2;
    const int originalTEU = ship->info.teuTerpakai;
    const double originalWeight = ship->info.totalBeratTon;
    ElmKontainer* const originalFirstChild = ship->firstKontainer;

    const std::string transcript = runExistingApplicationSession(
        app, "2\\n11\\nMSKU1234565\\nY\\n0\\n");

    assert(transcript.find("agregat TEU/berat kapal tidak cocok dengan traversal Child aktif") !=
           std::string::npos);
    assert(ship->firstKontainer == originalFirstChild);
    assert(ship->firstKontainer == child);
    assert(child->ownerShip == ship);
    assert(child->next == nullptr);
    assert(ship->info.teuTerpakai == originalTEU);
    assert(ship->info.totalBeratTon == originalWeight);
    assert(findNodeBST(app.*access(ApplicationBstRootAccess{}), "MSKU1234565") == record);
    assert(record->info.status == StatusKontainer::DIMUAT);
    assert(record->info.kodeKapal == "KPL-AGG-PREFLIGHT");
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
    testLoadRejectsCorruptShipAggregateAtomically();
    testUnloadRejectsCorruptShipAggregateAtomically();
    testPermanentDeleteRejectsCorruptShipAggregateAtomically();
    testAdaptiveWeightFormatterAndHeaviestReport();
    testAsciiWhitespaceNormalizationHelper();
    testUnbalancedDiagnostics();
    testBSTDiagnosticMetrics();
    testBSTDiagnosticsCacheMissAndMutationInvalidation();
    testBSTSidewaysDiagnosticsOutputAndMetrics();
    testDemoAndAudit();
    testInteractiveWorkflow();
    testCapacityAndDuplicateProtection();
    testDemoTransactionSequence();
    testWeightPrecisionRegression();
    testTinyPositiveResidualAfterUnload();
    testTinyPositiveResidualAfterTransshipment();
    testTinyPositiveResidualAfterPermanentDelete();
    testManyDecimalWeightAggregates();
    testCaseInsensitiveOwnerAndCountryGrouping();
    testContainerSizeRejectedBeforeOtherDetails();
    testExternalReferenceMenuIsSeparate();
    std::cout << "ALL SELF-TESTS PASSED\n";
    return 0;
}
