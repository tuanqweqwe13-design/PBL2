#ifndef CITY_BUS_TICKET_H
#define CITY_BUS_TICKET_H

#include "Ticket.h"

enum class CityTicketType {
    SINGLE_PASS = 0,          // Vé lượt (Đồng giá, 1 lần lên xe trên tuyến đã chọn, hết hạn cuối ngày mua)
    MONTHLY_SINGLE_ROUTE = 1, // Vé tháng đơn tuyến (Không giới hạn lượt trong 30 ngày trên 1 tuyến cố định)
    MONTHLY_INTER_ROUTE = 2   // Vé tháng liên tuyến (Không giới hạn lượt trong 30 ngày trên toàn bộ tuyến nội thành)
};

class CityBusTicket : public Ticket {
private:
    CityTicketType ticketType;
    std::string routeId;
    std::string expiryDate;
    std::string departureTime;
    std::string arrivalTime;
    int scanCount;

public:
    CityBusTicket();
    CityBusTicket(const std::string& ticketId, const std::string& passengerName,
                  const std::string& passengerPhone, const std::string& bookingDate,
                  double basePrice, CityTicketType ticketType,
                  const std::string& routeId, const std::string& expiryDate = "",
                  const std::string& departureTime = "05:30",
                  const std::string& arrivalTime = "21:00",
                  int scanCount = 0);
    virtual ~CityBusTicket();

    CityTicketType getTicketType() const;
    void setTicketType(CityTicketType type);

    std::string getRouteId() const;
    void setRouteId(const std::string& routeId);

    std::string getExpiryDate() const;
    void setExpiryDate(const std::string& expiryDate);

    std::string getDepartureTime() const;
    void setDepartureTime(const std::string& departureTime);

    std::string getArrivalTime() const;
    void setArrivalTime(const std::string& arrivalTime);

    int getScanCount() const;
    void setScanCount(int count);
    void incrementScanCount();

    bool isSingleRideUsed() const;
    bool isInterRouteMonthly() const;
    bool isExpired(const std::string& checkDate = "") const;
    std::string getTicketTypeLabel() const;

    static std::string getCurrentDateStr();
    static std::string addDaysToDate(const std::string& dateStr, int days);
    static int compareDates(const std::string& d1, const std::string& d2);
    static std::string calculateExpiryDate(const std::string& bookingDate, CityTicketType type);

    virtual double calculateFinalPrice() const override;
    virtual std::string getSummary() const override;
};

#endif
