#ifndef INTERCITY_BUS_TICKET_H
#define INTERCITY_BUS_TICKET_H

#include "Ticket.h"

class IntercityBusTicket : public Ticket {
private:
    std::string tripId;
    int seatNumber;
    std::string pickupStation;
    std::string dropoffStation;
    double extraLuggageFee;

public:
    IntercityBusTicket();
    IntercityBusTicket(const std::string& ticketId, const std::string& passengerName,
                       const std::string& passengerPhone, const std::string& bookingDate,
                       double basePrice, const std::string& tripId, int seatNumber,
                       const std::string& pickupStation, const std::string& dropoffStation,
                       double extraLuggageFee = 0.0);
    virtual ~IntercityBusTicket();

    std::string getTripId() const;
    void setTripId(const std::string& tripId);

    int getSeatNumber() const;
    void setSeatNumber(int seatNo);

    std::string getPickupStation() const;
    void setPickupStation(const std::string& station);

    std::string getDropoffStation() const;
    void setDropoffStation(const std::string& station);

    double getExtraLuggageFee() const;
    void setExtraLuggageFee(double fee);

    virtual double calculateFinalPrice() const override;
    virtual std::string getSummary() const override;
};

#endif
