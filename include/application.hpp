#ifndef APPLICATION_HPP
#define APPLICATION_HPP

#include "models.hpp"

#include <iosfwd>
#include <string>

class Application {
public:
    Application();
    ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    void run();
    bool loadDemoData(std::ostream& output);
    bool runIntegrityAudit(std::ostream& output) const;
    int containerCount() const;
    int shipCount() const;

private:
    ListKapal daftarKapal_;
    NodeBST* rootBST_;

    void printHeader() const;
    void printMainMenu() const;
    void handleMenuChoice(int choice, bool& running);
    void addShip(bool& running);
    void registerContainer(bool& running);
    void loadContainer(bool& running);
    void unloadContainer(bool& running);
    void trackContainer(bool& running) const;
    void showShips() const;
    void showRequiredReports() const;
    void transshipment(bool& running);
    void countryRecap() const;
    void permanentDeleteContainer(bool& running);
    void deleteShip(bool& running);
    void showMLLStatistics() const;
    void showBSTMenu(bool& running) const;
    bool loadContainerInternal(const std::string& shipCode,
                               const std::string& containerNumber,
                               const std::string& cargo,
                               std::string& message);
    bool unloadContainerInternal(const std::string& shipCode,
                                 const std::string& containerNumber,
                                 std::string& message);
    bool auditRegistryNode(const NodeBST* node, std::ostream& output) const;
    void printContainerRecord(const InfoBST& info) const;
};

#endif
