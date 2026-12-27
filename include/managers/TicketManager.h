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
    /// Hủy vé (tự chặn vé đã quét/hết hạn/chuyến đã qua) và mở khóa ghế trên Trip
    bool cancelTicket(const std::string& ticketId, TripManager* tripMgr = nullptr);
    Ticket* findTicket(const std::string& ticketId) const;
    /// Kiểm soát 6 bước khi quét vé xe bus nội đô lên xe
    ScanTicketResult scanCityTicket(const std::string& ticketId, const std::string& routeId,
                                    RouteManager* routeMgr = nullptr, const std::string& checkDate = "");
    /// Sinh mã vé tự động không trùng (VD: TC_501, TI_701)
    std::string getNextTicketId(const std::string& prefix, int startBase) const;
    double calculateTotalRevenue() const;
    std::vector<CustomerStat> getTopCustomerStats() const;
    std::vector<RouteStat> getTopRouteStats(RouteManager& routeMgr, TripManager& tripMgr) const;
    std::vector<BusStat> getTopBusStats(BusManager& busMgr, TripManager& tripMgr) const;

    LinkedList<Ticket*>& getTicketList();
    const LinkedList<Ticket*>& getTicketList() const;
};

#endif
