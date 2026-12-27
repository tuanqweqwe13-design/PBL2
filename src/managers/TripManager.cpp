#include "managers/TripManager.h"

TripManager::TripManager() {}

TripManager::~TripManager() {
    tripList.clear();
}

void TripManager::addTrip(const Trip& trip) {
    tripList.add(trip);
}

bool TripManager::removeTrip(const std::string& tripId) {
    for (int i = 0; i < tripList.size(); i++) {
        if (tripList[i].getTripId() == tripId) {
            return tripList.removeAt(i);
        }
    }
    return false;
}

Trip* TripManager::findTrip(const std::string& tripId) {
    for (int i = 0; i < tripList.size(); i++) {
        if (tripList[i].getTripId() == tripId) {
            return &(tripList[i]);
        }
    }
    return nullptr;
}

Trip* TripManager::getMostBookedTrip() {
    if (tripList.isEmpty()) return nullptr;
    int maxBooked = -1;
    Trip* res = nullptr;
    for (int i = 0; i < tripList.size(); i++) {
        int booked = tripList[i].getTotalSeats() - tripList[i].getAvailableSeatsCount();
        if (booked > maxBooked) {
            maxBooked = booked;
            res = &(tripList[i]);
        }
    }
    return res;
}

Trip* TripManager::getLeastBookedTrip() {
    if (tripList.isEmpty()) return nullptr;
    int minBooked = 999999;
    Trip* res = nullptr;
    for (int i = 0; i < tripList.size(); i++) {
        int booked = tripList[i].getTotalSeats() - tripList[i].getAvailableSeatsCount();
        if (booked < minBooked) {
            minBooked = booked;
            res = &(tripList[i]);
        }
    }
    return res;
}

Trip* TripManager::getHighestOccupancyTrip(double& outRate) {
    if (tripList.isEmpty()) {
        outRate = 0.0;
        return nullptr;
    }
    double maxRate = -1.0;
    Trip* res = nullptr;
    for (int i = 0; i < tripList.size(); i++) {
        int total = tripList[i].getTotalSeats();
        int booked = total - tripList[i].getAvailableSeatsCount();
        double rate = (total > 0) ? ((double)booked / total * 100.0) : 0.0;
        if (rate > maxRate) {
            maxRate = rate;
            res = &(tripList[i]);
        }
    }
    outRate = maxRate;
    return res;
}

Trip* TripManager::getLowestOccupancyTrip(double& outRate) {
    if (tripList.isEmpty()) {
        outRate = 0.0;
        return nullptr;
    }
    double minRate = 101.0;
    Trip* res = nullptr;
    for (int i = 0; i < tripList.size(); i++) {
        int total = tripList[i].getTotalSeats();
        int booked = total - tripList[i].getAvailableSeatsCount();
        double rate = (total > 0) ? ((double)booked / total * 100.0) : 0.0;
        if (rate < minRate) {
            minRate = rate;
            res = &(tripList[i]);
        }
    }
    outRate = minRate;
    return res;
}

LinkedList<Trip>& TripManager::getTripList() {
    return tripList;
}

const LinkedList<Trip>& TripManager::getTripList() const {
    return tripList;
}
