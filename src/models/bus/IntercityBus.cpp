#include "models/bus/IntercityBus.h"

IntercityBus::IntercityBus()
    : Bus("", "", 0, BusType::INTERCITY), hasAirConditioner(true),
      hasLuggageCompartment(true), totalSeats(0) {}

IntercityBus::IntercityBus(const std::string& busPlate, const std::string& driverName,
                           int totalSeats, bool hasAC, bool hasLuggage)
    : Bus(busPlate, driverName, totalSeats, BusType::INTERCITY),
      hasAirConditioner(hasAC), hasLuggageCompartment(hasLuggage), totalSeats(totalSeats) {}

IntercityBus::~IntercityBus() {}

bool IntercityBus::getHasAirConditioner() const {
    return hasAirConditioner;
}

void IntercityBus::setHasAirConditioner(bool hasAC) {
    this->hasAirConditioner = hasAC;
}

bool IntercityBus::getHasLuggageCompartment() const {
    return hasLuggageCompartment;
}

void IntercityBus::setHasLuggageCompartment(bool hasLuggage) {
    this->hasLuggageCompartment = hasLuggage;
}

int IntercityBus::getTotalSeats() const {
    return totalSeats;
}

void IntercityBus::setTotalSeats(int seats) {
    this->totalSeats = seats;
    this->totalCapacity = seats;
}

std::string IntercityBus::getSummary() const {
    return "[IntercityBus] " + busPlate +
           " | TX: " + driverName +
           " | Ghe: " + std::to_string(totalSeats) +
           " | Dieu hoa: " + (hasAirConditioner ? "Co" : "Khong") +
           " | Ham xe: " + (hasLuggageCompartment ? "Co" : "Khong");
}
