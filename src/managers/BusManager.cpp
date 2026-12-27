#include "managers/BusManager.h"

BusManager::BusManager() {}

BusManager::~BusManager() {
    for (int i = 0; i < busList.size(); i++) {
        delete busList[i];
    }
    busList.clear();
}

void BusManager::addBus(Bus* bus) {
    if (bus != nullptr) {
        busList.add(bus);
    }
}

bool BusManager::removeBus(const std::string& busPlate) {
    for (int i = 0; i < busList.size(); i++) {
        if (busList[i]->getBusPlate() == busPlate) {
            delete busList[i];
            return busList.removeAt(i);
        }
    }
    return false;
}

Bus* BusManager::findBus(const std::string& busPlate) const {
    for (int i = 0; i < busList.size(); i++) {
        if (busList[i]->getBusPlate() == busPlate) {
            return busList[i];
        }
    }
    return nullptr;
}

LinkedList<Bus*>& BusManager::getBusList() {
    return busList;
}

const LinkedList<Bus*>& BusManager::getBusList() const {
    return busList;
}
