#include "managers/TicketManager.h"
#include "managers/TripManager.h"
#include "managers/RouteManager.h"
#include "managers/BusManager.h"
#include "models/bus/CityBus.h"
#include "models/ticket/CityBusTicket.h"
#include "models/ticket/IntercityBusTicket.h"
#include <algorithm>
#include <ctime>
#include <iostream>
#include <iomanip>
#include <vector>

namespace {
bool isDateBeforeToday(const std::string& ddmmyyyy) {
    if (ddmmyyyy.length() != 10 || ddmmyyyy[2] != '/' || ddmmyyyy[5] != '/') return false;
    int d = 0, m = 0, y = 0;
    try {
        d = std::stoi(ddmmyyyy.substr(0, 2));
        m = std::stoi(ddmmyyyy.substr(3, 2));
        y = std::stoi(ddmmyyyy.substr(6, 4));
    } catch (...) {
        return false;
    }
    std::time_t now = std::time(nullptr);
    std::tm* lt = std::localtime(&now);
    if (!lt) return false;
    int curY = lt->tm_year + 1900;
    int curM = lt->tm_mon + 1;
    int curD = lt->tm_mday;
    if (y != curY) return y < curY;
    if (m != curM) return m < curM;
    return d < curD;
}
}

TicketManager::TicketManager() {}

TicketManager::~TicketManager() {
    for (int i = 0; i < ticketList.size(); i++) {
        delete ticketList[i];
    }
    ticketList.clear();
}

void TicketManager::addTicket(Ticket* ticket) {
    if (ticket != nullptr) {
        ticketList.add(ticket);
    }
}

bool TicketManager::cancelTicket(const std::string& ticketId, TripManager* tripMgr) {
    for (int i = 0; i < ticketList.size(); i++) {
        if (ticketList[i]->getTicketId() == ticketId) {
            if (ticketList[i]->getStatus() == TicketStatus::CANCELLED) {
                return false;
            }
            if (CityBusTicket* ct = dynamic_cast<CityBusTicket*>(ticketList[i])) {
                if (ct->getTicketType() == CityTicketType::SINGLE_PASS && ct->isSingleRideUsed()) {
                    return false;
                }
                if (ct->isExpired(CityBusTicket::getCurrentDateStr())) {
                    return false;
                }
            }
            if (IntercityBusTicket* it = dynamic_cast<IntercityBusTicket*>(ticketList[i])) {
                if (tripMgr != nullptr) {
                    Trip* t = tripMgr->findTrip(it->getTripId());
                    if (t != nullptr && isDateBeforeToday(t->getDepartureDate())) {
                        return false;
                    }
                }
            }
            ticketList[i]->setStatus(TicketStatus::CANCELLED);

            if (tripMgr != nullptr) {
                IntercityBusTicket* it = dynamic_cast<IntercityBusTicket*>(ticketList[i]);
                if (it != nullptr) {
                    Trip* t = tripMgr->findTrip(it->getTripId());
                    if (t != nullptr) {
                        t->cancelSeat(it->getSeatNumber());
                    }
                }
            }
            return true;
        }
    }
    return false;
}

Ticket* TicketManager::findTicket(const std::string& ticketId) const {
    for (int i = 0; i < ticketList.size(); i++) {
        if (ticketList[i]->getTicketId() == ticketId) {
            return ticketList[i];
        }
    }
    return nullptr;
}

std::string TicketManager::getNextTicketId(const std::string& prefix, int startBase) const {
    int maxId = startBase;
    for (int i = 0; i < ticketList.size(); i++) {
        const std::string& id = ticketList[i]->getTicketId();
        if (id.rfind(prefix, 0) == 0) {
            try {
                int num = std::stoi(id.substr(prefix.length()));
                if (num > maxId) maxId = num;
            } catch (...) {}
        }
    }
    return prefix + std::to_string(maxId + 1);
}

ScanTicketResult TicketManager::scanCityTicket(const std::string& ticketId, const std::string& routeId,
                                               RouteManager* routeMgr, const std::string& checkDate) {
    Ticket* t = findTicket(ticketId);
    if (t == nullptr) {
        return {false, "Không tìm thấy mã vé [" + ticketId + "] trong hệ thống!"};
    }

    if (t->getStatus() == TicketStatus::CANCELLED) {
        return {false, "Vé [" + ticketId + "] đã bị hủy, không còn giá trị sử dụng!"};
    }

    CityBusTicket* ct = dynamic_cast<CityBusTicket*>(t);
    if (ct == nullptr) {
        return {false, "Vé [" + ticketId + "] là vé xe liên tỉnh, không thể quét trên xe buýt nội thành!"};
    }

    if (routeMgr != nullptr) {
        Route* r = routeMgr->findRoute(routeId);
        if (r == nullptr || r->getRouteType() != BusType::CITY) {
            return {false, "Mã tuyến [" + routeId + "] không phải tuyến buýt nội thành hợp lệ thuộc hệ thống!"};
        }
    }

    std::string today = checkDate.empty() ? CityBusTicket::getCurrentDateStr() : checkDate;
    std::string effectiveExpiry = ct->getExpiryDate().empty() ? ct->getBookingDate() : ct->getExpiryDate();

    if (ct->isExpired(today)) {
        if (ct->getTicketType() == CityTicketType::SINGLE_PASS) {
            return {false, "Vé lượt [" + ticketId + "] đã hết hạn vào cuối ngày mua (" + effectiveExpiry + ")!"};
        }
        return {false, "Vé tháng [" + ticketId + "] đã hết hạn sử dụng (Hạn dùng: " + effectiveExpiry + ")!"};
    }

    CityTicketType type = ct->getTicketType();
    if (type == CityTicketType::SINGLE_PASS) {
        if (ct->getRouteId() != routeId) {
            return {false, "Vé lượt [" + ticketId + "] chỉ hợp lệ trên tuyến đã chọn [" + ct->getRouteId() + "], không thể quét lên tuyến [" + routeId + "]!"};
        }
        if (ct->isSingleRideUsed()) {
            return {false, "Vé lượt [" + ticketId + "] đã được sử dụng (1/1 lượt), không thể quét lại lần nữa!"};
        }
        ct->incrementScanCount();
        return {true, "Quét VÉ LƯỢT [" + ticketId + "] lên tuyến [" + routeId + "] thành công! (Đã sử dụng 1/1 lượt - Hết hạn cuối ngày " + effectiveExpiry + ")"};
    } else if (type == CityTicketType::MONTHLY_SINGLE_ROUTE) {
        if (ct->getRouteId() != routeId) {
            return {false, "Vé tháng đơn tuyến [" + ticketId + "] chỉ quét được trên đúng tuyến đã đăng ký [" + ct->getRouteId() + "], không hợp lệ trên tuyến [" + routeId + "]!"};
        }
        ct->incrementScanCount();
        return {true, "Quét VÉ THÁNG ĐƠN TUYẾN [" + ticketId + "] trên tuyến [" + routeId + "] thành công! (Không giới hạn lượt đến " + effectiveExpiry + " | Lượt quét thứ " + std::to_string(ct->getScanCount()) + ")"};
    } else {
        ct->incrementScanCount();
        return {true, "Quét VÉ THÁNG LIÊN TUYẾN [" + ticketId + "] trên tuyến [" + routeId + "] thành công! (Áp dụng toàn hệ thống nội thành đến " + effectiveExpiry + " | Lượt quét thứ " + std::to_string(ct->getScanCount()) + ")"};
    }
}

void TicketManager::displayAllTickets() const {
    std::cout << "\n======================== DANH SÁCH TẤT CẢ VÉ XE ========================\n";
    if (ticketList.isEmpty()) {
        std::cout << "Chưa có vé nào được bán!\n";
        return;
    }
    for (int i = 0; i < ticketList.size(); i++) {
        ticketList[i]->printTicket();
    }
}

void TicketManager::displayTicketsByPhone(const std::string& phone) const {
    std::cout << "\n>>> DANH SÁCH VÉ CỦA KHÁCH HÀNG SỐ ĐT: " << phone << " <<<\n";
    bool found = false;
    for (int i = 0; i < ticketList.size(); i++) {
        if (ticketList[i]->getPassengerPhone() == phone) {
            ticketList[i]->printTicket();
            found = true;
        }
    }
    if (!found) {
        std::cout << "Không tìm thấy vé nào liên quan đến số điện thoại này!\n";
    }
}

double TicketManager::calculateTotalRevenue() const {
    double total = 0.0;
    for (int i = 0; i < ticketList.size(); i++) {
        if (ticketList[i]->getStatus() == TicketStatus::PAID) {
            total += ticketList[i]->calculateFinalPrice();
        }
    }
    return total;
}

std::vector<CustomerStat> TicketManager::getTopCustomerStats() const {
    std::vector<CustomerStat> stats;
    for (int i = 0; i < ticketList.size(); i++) {
        if (ticketList[i]->getStatus() != TicketStatus::PAID) continue;

        std::string phone = ticketList[i]->getPassengerPhone();
        std::string name = ticketList[i]->getPassengerName();
        double price = ticketList[i]->calculateFinalPrice();

        bool found = false;
        for (size_t j = 0; j < stats.size(); j++) {
            if (stats[j].phone == phone) {
                stats[j].totalSpent += price;
                stats[j].ticketCount++;
                found = true;
                break;
            }
        }
        if (!found) {
            stats.push_back({name, phone, price, 1});
        }
    }

    std::sort(stats.begin(), stats.end(), [](const CustomerStat& a, const CustomerStat& b) {
        return a.totalSpent > b.totalSpent;
    });
    return stats;
}

std::vector<RouteStat> TicketManager::getTopRouteStats(RouteManager& routeMgr, TripManager& tripMgr) const {
    std::vector<RouteStat> routeStats;
    const LinkedList<Route>& allRoutes = routeMgr.getRouteList();
    for (int i = 0; i < allRoutes.size(); i++) {
        routeStats.push_back({
            allRoutes[i].getRouteId(),
            allRoutes[i].getRouteName(),
            (allRoutes[i].getRouteType() == BusType::CITY) ? "Nội thành" : "Liên tỉnh",
            0,
            0.0
        });
    }

    for (int i = 0; i < ticketList.size(); i++) {
        if (ticketList[i]->getStatus() != TicketStatus::PAID) continue;
        std::string rId;
        if (CityBusTicket* ct = dynamic_cast<CityBusTicket*>(ticketList[i])) {
            rId = ct->getRouteId();
        } else if (IntercityBusTicket* it = dynamic_cast<IntercityBusTicket*>(ticketList[i])) {
            Trip* tr = tripMgr.findTrip(it->getTripId());
            if (tr) rId = tr->getRouteId();
        }
        if (rId.empty()) continue;

        double price = ticketList[i]->calculateFinalPrice();
        int foundIdx = -1;
        for (size_t j = 0; j < routeStats.size(); j++) {
            if (routeStats[j].routeId == rId) {
                foundIdx = static_cast<int>(j);
                break;
            }
        }
        if (foundIdx != -1) {
            routeStats[foundIdx].totalRev += price;
            routeStats[foundIdx].ticketCount++;
        } else if (rId == "ALL") {
            routeStats.push_back({"ALL", "Vé tháng liên tuyến (Toàn hệ thống)", "Nội thành", 1, price});
        } else {
            Route* r = routeMgr.findRoute(rId);
            routeStats.push_back({
                rId,
                r ? r->getRouteName() : "(Chưa đặt tên)",
                (r && r->getRouteType() == BusType::CITY) ? "Nội thành" : "Liên tỉnh",
                1,
                price
            });
        }
    }

    std::sort(routeStats.begin(), routeStats.end(), [](const RouteStat& a, const RouteStat& b) {
        return a.totalRev > b.totalRev;
    });
    return routeStats;
}

std::vector<BusStat> TicketManager::getTopBusStats(BusManager& busMgr, TripManager& tripMgr) const {
    std::vector<BusStat> busStats;
    const LinkedList<Bus*>& allBuses = busMgr.getBusList();
    for (int i = 0; i < allBuses.size(); i++) {
        busStats.push_back({
            allBuses[i]->getBusPlate(),
            allBuses[i]->getDriverName(),
            (allBuses[i]->getType() == BusType::CITY) ? "Xe bus nội thành" : "Xe khách liên tỉnh",
            0,
            0.0
        });
    }

    for (int i = 0; i < ticketList.size(); i++) {
        if (ticketList[i]->getStatus() != TicketStatus::PAID) continue;
        double price = ticketList[i]->calculateFinalPrice();

        if (IntercityBusTicket* it = dynamic_cast<IntercityBusTicket*>(ticketList[i])) {
            Trip* tr = tripMgr.findTrip(it->getTripId());
            if (tr) {
                const std::string& plate = tr->getBusPlate();
                for (size_t j = 0; j < busStats.size(); j++) {
                    if (busStats[j].busPlate == plate) {
                        busStats[j].totalRev += price;
                        busStats[j].ticketCount++;
                        break;
                    }
                }
            }
        } else if (CityBusTicket* ct = dynamic_cast<CityBusTicket*>(ticketList[i])) {
            const std::string& rId = ct->getRouteId();
            bool isAllCity = (ct->isInterRouteMonthly() || rId == "ALL");
            std::vector<int> matchingIndices;
            for (int j = 0; j < allBuses.size(); j++) {
                CityBus* cb = dynamic_cast<CityBus*>(allBuses[j]);
                if (cb && (isAllCity || cb->getRouteId() == rId)) {
                    matchingIndices.push_back(j);
                }
            }
            if (!matchingIndices.empty()) {
                double splitPrice = price / static_cast<double>(matchingIndices.size());
                for (int idx : matchingIndices) {
                    busStats[idx].totalRev += splitPrice;
                    busStats[idx].ticketCount++;
                }
            }
        }
    }

    std::sort(busStats.begin(), busStats.end(), [](const BusStat& a, const BusStat& b) {
        return a.totalRev > b.totalRev;
    });
    return busStats;
}

void TicketManager::displayTopSpendingPassenger() const {
    std::vector<CustomerStat> stats = getTopCustomerStats();
    if (stats.empty()) {
        std::cout << "\nChưa có dữ liệu hành khách đặt vé hợp lệ!\n";
        return;
    }

    const CustomerStat& top = stats[0];
    std::cout << "\n================ KHÁCH HÀNG CHI TIÊU NHIỀU TIỀN NHẤT ================\n";
    std::cout << " Họ và tên        : " << top.name << "\n";
    std::cout << " Số điện thoại    : " << top.phone << "\n";
    std::cout << " Số lượng vé mua  : " << top.ticketCount << " vé\n";
    std::cout << " Tổng tiền đã chi : " << (long long)top.totalSpent << " VNĐ\n";
    std::cout << "=====================================================================\n";
}

void TicketManager::displayTopPassengers(int limit) const {
    std::vector<CustomerStat> stats = getTopCustomerStats();
    if (stats.empty()) {
        std::cout << "\nChưa có dữ liệu hành khách đặt vé hợp lệ!\n";
        return;
    }

    int n = (static_cast<int>(stats.size()) < limit) ? static_cast<int>(stats.size()) : limit;
    std::cout << "\n================= TOP " << n << " KHÁCH HÀNG CHI TIÊU NHIỀU TIỀN NHẤT =================\n";
    std::cout << std::left << std::setw(6)  << "Hạng"
              << std::setw(26) << "Họ và tên"
              << std::setw(16) << "Số điện thoại"
              << std::setw(12) << "Số vé"
              << "Tổng chi tiêu (VNĐ)\n";
    std::cout << "--------------------------------------------------------------------------------\n";
    for (int i = 0; i < n; i++) {
        std::cout << std::left << std::setw(6)  << (i + 1)
                  << std::setw(26) << stats[i].name
                  << std::setw(16) << stats[i].phone
                  << std::setw(12) << stats[i].ticketCount
                  << (long long)stats[i].totalSpent << " VNĐ\n";
    }
    std::cout << "================================================================================\n";
}

LinkedList<Ticket*>& TicketManager::getTicketList() {
    return ticketList;
}
