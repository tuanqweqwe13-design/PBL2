#ifndef TICKET_MANAGER_H
#define TICKET_MANAGER_H

#include "../models/ticket/Ticket.h"
#include "../core/LinkedList.h"
#include <vector>

class TripManager;
class RouteManager;
class BusManager;

struct ScanTicketResult {
    bool success;
    std::string message;
};

struct CustomerStat {
    std::string name;
    std::string phone;
    double totalSpent;
    int ticketCount;
};

struct RouteStat {
    std::string routeId;
    std::string routeName;
    std::string routeType;
    int ticketCount;
    double totalRev;
};

struct BusStat {
    std::string busPlate;
    std::string driverName;
    std::string busType;
    int ticketCount;
    double totalRev;
};

class TicketManager {
private:
    LinkedList<Ticket*> ticketList;

public:
    TicketManager();
    ~TicketManager();

    void addTicket(Ticket* ticket);
    bool cancelTicket(const std::string& ticketId, TripManager* tripMgr = nullptr);
    Ticket* findTicket(const std::string& ticketId) const;
    ScanTicketResult scanCityTicket(const std::string& ticketId, const std::string& routeId,
                                    RouteManager* routeMgr = nullptr, const std::string& checkDate = "");
    std::string getNextTicketId(const std::string& prefix, int startBase) const;
    void displayAllTickets() const;
    void displayTicketsByPhone(const std::string& phone) const;
    double calculateTotalRevenue() const;
    std::vector<CustomerStat> getTopCustomerStats() const;
    std::vector<RouteStat> getTopRouteStats(RouteManager& routeMgr, TripManager& tripMgr) const;
    std::vector<BusStat> getTopBusStats(BusManager& busMgr, TripManager& tripMgr) const;
    void displayTopPassengers(int limit = 10) const;
    void displayTopSpendingPassenger() const;

    LinkedList<Ticket*>& getTicketList();
};

#endif
