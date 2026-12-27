#include "models/ticket/IntercityBusTicket.h"

IntercityBusTicket::IntercityBusTicket()
    : Ticket("", "", "", "", 0.0), tripId(""), seatNumber(0),
      pickupStation(""), dropoffStation(""), extraLuggageFee(0.0) {}

IntercityBusTicket::IntercityBusTicket(const std::string& ticketId, const std::string& passengerName,
                                       const std::string& passengerPhone, const std::string& bookingDate,
                                       double basePrice, const std::string& tripId, int seatNumber,
                                       const std::string& pickupStation, const std::string& dropoffStation,
                                       double extraLuggageFee)
    : Ticket(ticketId, passengerName, passengerPhone, bookingDate, basePrice),
      tripId(tripId), seatNumber(seatNumber), pickupStation(pickupStation),
      dropoffStation(dropoffStation), extraLuggageFee(extraLuggageFee) {}

IntercityBusTicket::~IntercityBusTicket() {}

std::string IntercityBusTicket::getTripId() const {
    return tripId;
}

void IntercityBusTicket::setTripId(const std::string& tripId) {
    this->tripId = tripId;
}

int IntercityBusTicket::getSeatNumber() const {
    return seatNumber;
}

void IntercityBusTicket::setSeatNumber(int seatNo) {
    this->seatNumber = seatNo;
}

std::string IntercityBusTicket::getPickupStation() const {
    return pickupStation;
}

void IntercityBusTicket::setPickupStation(const std::string& station) {
    this->pickupStation = station;
}

std::string IntercityBusTicket::getDropoffStation() const {
    return dropoffStation;
}

void IntercityBusTicket::setDropoffStation(const std::string& station) {
    this->dropoffStation = station;
}

double IntercityBusTicket::getExtraLuggageFee() const {
    return extraLuggageFee;
}

void IntercityBusTicket::setExtraLuggageFee(double fee) {
    this->extraLuggageFee = fee;
}

double IntercityBusTicket::calculateFinalPrice() const {
    return basePrice + extraLuggageFee;
}

std::string IntercityBusTicket::getSummary() const {
    return ticketId + " | Chuyen: " + tripId +
           " | Ghe: " + std::to_string(seatNumber) +
           " | Gia: " + std::to_string(static_cast<long long>(calculateFinalPrice())) + " VND";
}
