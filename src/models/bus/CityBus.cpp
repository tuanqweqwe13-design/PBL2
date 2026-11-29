#include "models/bus/CityBus.h"
#include <iomanip>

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

void CityBus::displayBusInfo() const {
    std::cout << "[Xe bus nội đô DanaBus] | Biển số: " << std::left << std::setw(12) << busPlate
              << " | Tuyến phục vụ: " << std::setw(8) << (routeId.empty() ? "(Chưa)" : routeId)
              << " | Tài xế: " << std::setw(20) << driverName
              << " | Ghế ngồi: " << std::setw(4) << seatingSeats
              << " | Chỗ đứng: " << std::setw(4) << standingSpaces
              << " | Tổng tải: " << totalCapacity << "\n";
}
