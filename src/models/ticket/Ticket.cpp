#include "models/ticket/Ticket.h"

Ticket::Ticket()
    : ticketId(""), passengerName(""), passengerPhone(""),
      bookingDate(""), basePrice(0.0), status(TicketStatus::PAID) {}

Ticket::Ticket(const std::string& ticketId, const std::string& passengerName,
               const std::string& passengerPhone, const std::string& bookingDate,
               double basePrice, TicketStatus status)
    : ticketId(ticketId), passengerName(passengerName),
      passengerPhone(passengerPhone), bookingDate(bookingDate),
      basePrice(basePrice), status(status) {}

Ticket::~Ticket() {}

std::string Ticket::getTicketId() const {
    return ticketId;
}

void Ticket::setTicketId(const std::string& ticketId) {
    this->ticketId = ticketId;
}

std::string Ticket::getPassengerName() const {
    return passengerName;
}

void Ticket::setPassengerName(const std::string& name) {
    this->passengerName = name;
}

std::string Ticket::getPassengerPhone() const {
    return passengerPhone;
}

void Ticket::setPassengerPhone(const std::string& phone) {
    this->passengerPhone = phone;
}

std::string Ticket::getBookingDate() const {
    return bookingDate;
}

void Ticket::setBookingDate(const std::string& date) {
    this->bookingDate = date;
}

double Ticket::getBasePrice() const {
    return basePrice;
}

void Ticket::setBasePrice(double price) {
    this->basePrice = price;
}

TicketStatus Ticket::getStatus() const {
    return status;
}

void Ticket::setStatus(TicketStatus status) {
    this->status = status;
}
