#ifndef BUS_MANAGER_H
#define BUS_MANAGER_H

#include "../models/bus/Bus.h"
#include "../core/LinkedList.h"

class BusManager {
private:
    LinkedList<Bus*> busList;

public:
    BusManager();
    ~BusManager();

    void addBus(Bus* bus);
    bool removeBus(const std::string& busPlate);
    Bus* findBus(const std::string& busPlate) const;
    void displayAllBuses() const;
    void displayBusesByType(BusType type) const;
    void displayAllDrivers() const;

    LinkedList<Bus*>& getBusList();
};

#endif
