#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include <string>
#include "managers/BusManager.h"
#include "managers/RouteManager.h"
#include "managers/TripManager.h"
#include "managers/TicketManager.h"
#include "managers/AccountManager.h"
#include "managers/FileManager.h"

class ConsoleUI {
private:
    BusManager busMgr;
    RouteManager routeMgr;
    TripManager tripMgr;
    TicketManager ticketMgr;
    AccountManager accMgr;
    Account* currentAccount;

    std::string routeFile;
    std::string busFile;
    std::string tripFile;
    std::string ticketFile;
    std::string accountFile;
    std::string accountAltFile;

    void initSampleData();
    bool handleLogin();
    void handleRegister();
    void registerAccountInteractive(UserRole role, const std::string& headerTitle);
    void handleBuyCityTicket();
    void handleBuyIntercityTicket();
    void handleCheckSeatAvailability();
    void handleVehicleMenu();
    void handleDisplayAllVehicles();
    void handleAddBus();
    void handleRemoveBus();

    void handleRouteMenu();
    void handleDisplayRoutes(int filterType);
    void handleAddRoute();
    void handleRemoveRoute();

    void handleViewDrivers();
    void handleViewSoldTickets();
    void handleAnalytics();
    void handleTopPassengers();
    void handleTopRoutes();
    void handleTopBuses();
    void handleBookTicket();
    void handleScanCityTicket();
    void handleManageTickets();
    void handlePassengerPriority();
    void handleAdminVerifyPriority();
    void handlePassengerMenu();
    void handleAdminMenu();
    void handleStaffMenu();
    void handleAdminRegisterAccount();
    void handleStaffRegisterPassenger();

public:
    ConsoleUI();
    ~ConsoleUI();

    void run();
};

#endif
