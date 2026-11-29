#include "models/bus/IntercityBus.h"
#include <iomanip>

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

void IntercityBus::displayBusInfo() const {
    std::cout << "[Xe bus liên tỉnh liền kề] | Biển số: " << std::left << std::setw(12) << busPlate
              << " | Tài xế: " << std::setw(20) << driverName
              << " | Tổng số ghế: " << std::setw(4) << totalSeats
              << " | Điều hòa: " << (hasAirConditioner ? "Có" : "Không")
              << " | Hầm xe: " << (hasLuggageCompartment ? "Rộng rãi" : "Tiêu chuẩn") << "\n";
}
