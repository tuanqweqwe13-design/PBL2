#include "models/bus/CityBus.h"

CityBus::CityBus()
    : Bus("", "", 0, BusType::CITY), seatingSeats(0), standingSpaces(0), routeId("") {}

CityBus::CityBus(const std::string& busPlate, const std::string& driverName,
                 int seatingSeats, int standingSpaces, const std::string& routeId)
    : Bus(busPlate, driverName, seatingSeats + standingSpaces, BusType::CITY),
      seatingSeats(seatingSeats), standingSpaces(standingSpaces), routeId(routeId) {}

CityBus::~CityBus() {}

int CityBus::getSeatingSeats() const {
    return seatingSeats;
}

void CityBus::setSeatingSeats(int seats) {
    this->seatingSeats = seats;
    this->totalCapacity = this->seatingSeats + this->standingSpaces;
}

int CityBus::getStandingSpaces() const {
    return standingSpaces;
}

void CityBus::setStandingSpaces(int spaces) {
    this->standingSpaces = spaces;
    this->totalCapacity = this->seatingSeats + this->standingSpaces;
}

std::string CityBus::getRouteId() const {
    return routeId;
}

void CityBus::setRouteId(const std::string& routeId) {
    this->routeId = routeId;
}

std::string CityBus::getSummary() const {
    return "[CityBus] " + busPlate +
           " | Tuyen: " + (routeId.empty() ? "(Chua)" : routeId) +
           " | TX: " + driverName +
           " | Ghe: " + std::to_string(seatingSeats) +
           ", Dung: " + std::to_string(standingSpaces) +
           " (Tong: " + std::to_string(totalCapacity) + ")";
}
