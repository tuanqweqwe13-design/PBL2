#include "models/bus/Bus.h"

Bus::Bus() : busPlate(""), driverName(""), totalCapacity(0), type(BusType::CITY) {}

Bus::Bus(const std::string& busPlate, const std::string& driverName,
         int totalCapacity, BusType type)
    : busPlate(busPlate), driverName(driverName),
      totalCapacity(totalCapacity), type(type) {}

Bus::~Bus() {}

std::string Bus::getBusPlate() const {
    return busPlate;
}

void Bus::setBusPlate(const std::string& busPlate) {
    this->busPlate = busPlate;
}

std::string Bus::getDriverName() const {
    return driverName;
}

void Bus::setDriverName(const std::string& driverName) {
    this->driverName = driverName;
}

int Bus::getTotalCapacity() const {
    return totalCapacity;
}

void Bus::setTotalCapacity(int capacity) {
    this->totalCapacity = capacity;
}

BusType Bus::getType() const {
    return type;
}
