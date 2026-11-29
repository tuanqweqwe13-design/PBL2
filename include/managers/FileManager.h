#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "BusManager.h"
#include "RouteManager.h"
#include "TripManager.h"
#include "TicketManager.h"
#include "AccountManager.h"

class FileManager {
public:
    static void loadRoutes(RouteManager& routeMgr, const std::string& filename);
    static void saveRoutes(const RouteManager& routeMgr, const std::string& filename);

    static void loadBuses(BusManager& busMgr, const std::string& filename);
    static void saveBuses(const BusManager& busMgr, const std::string& filename);

    static void loadTrips(TripManager& tripMgr, const std::string& filename);
    static void saveTrips(const TripManager& tripMgr, const std::string& filename);

    static void loadTickets(TicketManager& ticketMgr, const std::string& filename);
    static void saveTickets(const TicketManager& ticketMgr, const std::string& filename);

    static void loadAccounts(AccountManager& accMgr, const std::string& filename);
    static void saveAccounts(const AccountManager& accMgr, const std::string& filename);
};

#endif
