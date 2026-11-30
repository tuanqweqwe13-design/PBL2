#include "models/ticket/CityBusTicket.h"
#include <iomanip>
#include <ctime>
#include <cstdio>

CityBusTicket::CityBusTicket()
    : Ticket("", "", "", "", 0.0), ticketType(CityTicketType::SINGLE_PASS),
      routeId(""), expiryDate(""), departureTime("05:30"), arrivalTime("21:00"),
      scanCount(0) {}

CityBusTicket::CityBusTicket(const std::string& ticketId, const std::string& passengerName,
                             const std::string& passengerPhone, const std::string& bookingDate,
                             double basePrice, CityTicketType ticketType,
                             const std::string& routeId, const std::string& expiryDate,
                             const std::string& departureTime, const std::string& arrivalTime,
                             int scanCount)
    : Ticket(ticketId, passengerName, passengerPhone, bookingDate, basePrice),
      ticketType(ticketType), routeId(routeId), expiryDate(expiryDate),
      departureTime(departureTime), arrivalTime(arrivalTime), scanCount(scanCount) {
    if (this->expiryDate.empty() && !this->bookingDate.empty()) {
        this->expiryDate = calculateExpiryDate(this->bookingDate, this->ticketType);
    }
}

CityBusTicket::~CityBusTicket() {}

CityTicketType CityBusTicket::getTicketType() const {
    return ticketType;
}

void CityBusTicket::setTicketType(CityTicketType type) {
    this->ticketType = type;
}

std::string CityBusTicket::getRouteId() const {
    return routeId;
}

void CityBusTicket::setRouteId(const std::string& routeId) {
    this->routeId = routeId;
}

std::string CityBusTicket::getExpiryDate() const {
    return expiryDate;
}

void CityBusTicket::setExpiryDate(const std::string& expiryDate) {
    this->expiryDate = expiryDate;
}

std::string CityBusTicket::getDepartureTime() const {
    return departureTime;
}

void CityBusTicket::setDepartureTime(const std::string& departureTime) {
    this->departureTime = departureTime;
}

std::string CityBusTicket::getArrivalTime() const {
    return arrivalTime;
}

void CityBusTicket::setArrivalTime(const std::string& arrivalTime) {
    this->arrivalTime = arrivalTime;
}

int CityBusTicket::getScanCount() const {
    return scanCount;
}

void CityBusTicket::setScanCount(int count) {
    this->scanCount = (count < 0) ? 0 : count;
}

void CityBusTicket::incrementScanCount() {
    this->scanCount++;
}

bool CityBusTicket::isSingleRideUsed() const {
    return ticketType == CityTicketType::SINGLE_PASS && scanCount >= 1;
}

bool CityBusTicket::isInterRouteMonthly() const {
    return ticketType == CityTicketType::MONTHLY_INTER_ROUTE;
}

static bool parseDateDMY(const std::string& s, int& d, int& m, int& y) {
    if (std::sscanf(s.c_str(), "%d/%d/%d", &d, &m, &y) != 3) {
        return false;
    }
    return d >= 1 && d <= 31 && m >= 1 && m <= 12 && y >= 1900;
}

std::string CityBusTicket::getCurrentDateStr() {
    std::time_t now = std::time(nullptr);
    std::tm* localTm = std::localtime(&now);
    if (!localTm) return "29/11/2026";
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%02d/%02d/%04d",
                  localTm->tm_mday, localTm->tm_mon + 1, localTm->tm_year + 1900);
    return std::string(buf);
}

std::string CityBusTicket::addDaysToDate(const std::string& dateStr, int days) {
    int d = 0, m = 0, y = 0;
    if (!parseDateDMY(dateStr, d, m, y)) {
        return dateStr;
    }
    std::tm t = {};
    t.tm_mday = d + days;
    t.tm_mon = m - 1;
    t.tm_year = y - 1900;
    t.tm_hour = 12;
    t.tm_isdst = -1;
    if (std::mktime(&t) == -1) {
        return dateStr;
    }
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%02d/%02d/%04d",
                  t.tm_mday, t.tm_mon + 1, t.tm_year + 1900);
    return std::string(buf);
}

int CityBusTicket::compareDates(const std::string& d1, const std::string& d2) {
    int day1 = 0, mon1 = 0, yr1 = 0;
    int day2 = 0, mon2 = 0, yr2 = 0;
    if (!parseDateDMY(d1, day1, mon1, yr1) || !parseDateDMY(d2, day2, mon2, yr2)) {
        return 0;
    }
    long long v1 = static_cast<long long>(yr1) * 10000LL + mon1 * 100LL + day1;
    long long v2 = static_cast<long long>(yr2) * 10000LL + mon2 * 100LL + day2;
    if (v1 < v2) return -1;
    if (v1 > v2) return 1;
    return 0;
}

std::string CityBusTicket::calculateExpiryDate(const std::string& bookingDate, CityTicketType type) {
    if (type == CityTicketType::SINGLE_PASS) {
        return bookingDate; // Hết hạn vào cuối ngày mua (23:59)
    }
    return addDaysToDate(bookingDate, 30); // Không giới hạn lượt trong 30 ngày
}

bool CityBusTicket::isExpired(const std::string& checkDate) const {
    std::string today = checkDate.empty() ? getCurrentDateStr() : checkDate;
    std::string effectiveExpiry = expiryDate.empty() ? bookingDate : expiryDate;
    if (effectiveExpiry.empty()) return false;
    return compareDates(today, effectiveExpiry) > 0;
}

std::string CityBusTicket::getTicketTypeLabel() const {
    switch (ticketType) {
        case CityTicketType::SINGLE_PASS:
            return "Vé lượt (Đồng giá - 1 lượt)";
        case CityTicketType::MONTHLY_SINGLE_ROUTE:
            return "Vé tháng đơn tuyến (1 tuyến / 30 ngày)";
        case CityTicketType::MONTHLY_INTER_ROUTE:
            return "Vé tháng liên tuyến (Toàn tuyến / 30 ngày)";
        default:
            return "Vé xe bus nội thành";
    }
}

double CityBusTicket::calculateFinalPrice() const {
    if (basePrice > 0.0) {
        return basePrice;
    }
    switch (ticketType) {
        case CityTicketType::SINGLE_PASS:
            return 6000.0;
        case CityTicketType::MONTHLY_SINGLE_ROUTE:
            return 130000.0;
        case CityTicketType::MONTHLY_INTER_ROUTE:
            return 200000.0;
        default:
            return basePrice;
    }
}

void CityBusTicket::printTicket() const {
    std::string typeStr = getTicketTypeLabel();
    std::string effectiveExpiry = expiryDate.empty() ? bookingDate : expiryDate;

    std::cout << "\n------------------------------------------------------\n";
    std::cout << "         VÉ XE BUS NỘI ĐÔ ĐÀ NẴNG (DANABUS)           \n";
    std::cout << "------------------------------------------------------\n";
    std::cout << " Mã vé          : " << ticketId << "\n";
    std::cout << " Hành khách     : " << passengerName << "\n";
    std::cout << " Số điện thoại  : " << passengerPhone << "\n";
    if (ticketType == CityTicketType::MONTHLY_INTER_ROUTE) {
        std::cout << " Tuyến áp dụng  : Toàn bộ các tuyến nội thành (Liên tuyến)\n";
    } else {
        std::cout << " Tuyến áp dụng  : " << routeId << "\n";
    }
    std::cout << " Giờ hoạt động  : " << departureTime << " - " << arrivalTime << "\n";
    std::cout << " Loại vé        : " << typeStr << "\n";
    std::cout << " Ngày mua       : " << bookingDate << "\n";
    if (ticketType == CityTicketType::SINGLE_PASS) {
        std::cout << " Hạn sử dụng    : " << effectiveExpiry << " (Hết hạn 23:59 cuối ngày mua)\n";
        std::cout << " Lượt sử dụng   : " << (scanCount >= 1 ? "Đã sử dụng (1/1 lượt)" : "Chưa sử dụng (0/1 lượt)") << "\n";
    } else {
        std::cout << " Hạn sử dụng    : " << effectiveExpiry << " (Không giới hạn lượt trong 30 ngày)\n";
        std::cout << " Số lần đã quét : " << scanCount << " lượt\n";
    }
    std::cout << " Thành tiền     : " << (long long)calculateFinalPrice() << " VNĐ\n";
    std::cout << " Trạng thái     : " << (status == TicketStatus::PAID ? "ĐÃ THANH TOÁN" : "ĐÃ HỦY") << "\n";
    std::cout << "------------------------------------------------------\n";
}
