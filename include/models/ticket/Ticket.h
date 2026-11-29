#ifndef TICKET_H
#define TICKET_H

#include <string>
#include <iostream>

enum class TicketStatus {
    PAID,
    CANCELLED
};

class Ticket {
protected:
    std::string ticketId;
    std::string passengerName;
    std::string passengerPhone;
    std::string bookingDate;
    double basePrice;
    TicketStatus status;

public:
    Ticket();
    Ticket(const std::string& ticketId, const std::string& passengerName,
           const std::string& passengerPhone, const std::string& bookingDate,
           double basePrice, TicketStatus status = TicketStatus::PAID);
    virtual ~Ticket();

    std::string getTicketId() const;
    void setTicketId(const std::string& ticketId);

    std::string getPassengerName() const;
    void setPassengerName(const std::string& name);

    std::string getPassengerPhone() const;
    void setPassengerPhone(const std::string& phone);

    std::string getBookingDate() const;
    void setBookingDate(const std::string& date);

    double getBasePrice() const;
    void setBasePrice(double price);

    TicketStatus getStatus() const;
    void setStatus(TicketStatus status);

    virtual double calculateFinalPrice() const = 0;
    virtual void printTicket() const = 0;
};

#endif
