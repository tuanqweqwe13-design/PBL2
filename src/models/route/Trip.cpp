#include "models/route/Trip.h"

Trip::Trip()
    : tripId(""), routeId(""), busPlate(""), departureDate(""), departureTime(""), totalSeats(30) {
    for (int i = 0; i < MAX_SEATS; i++) {
        seatsStatus[i] = false;
    }
}

Trip::Trip(const std::string& tripId, const std::string& routeId,
           const std::string& busPlate, const std::string& departureDate,
           const std::string& departureTime, int totalSeats)
    : tripId(tripId), routeId(routeId), busPlate(busPlate),
      departureDate(departureDate), departureTime(departureTime), totalSeats(totalSeats) {
    if (this->totalSeats > MAX_SEATS) this->totalSeats = MAX_SEATS;
    for (int i = 0; i < MAX_SEATS; i++) {
        seatsStatus[i] = false;
    }
}

Trip::~Trip() {}

std::string Trip::getTripId() const {
    return tripId;
}

void Trip::setTripId(const std::string& tripId) {
    this->tripId = tripId;
}

std::string Trip::getRouteId() const {
    return routeId;
}

void Trip::setRouteId(const std::string& routeId) {
    this->routeId = routeId;
}

std::string Trip::getBusPlate() const {
    return busPlate;
}

void Trip::setBusPlate(const std::string& busPlate) {
    this->busPlate = busPlate;
}

std::string Trip::getDepartureDate() const {
    return departureDate;
}

void Trip::setDepartureDate(const std::string& departureDate) {
    this->departureDate = departureDate;
}

std::string Trip::getDepartureTime() const {
    return departureTime;
}

void Trip::setDepartureTime(const std::string& departureTime) {
    this->departureTime = departureTime;
}

int Trip::getTotalSeats() const {
    return totalSeats;
}

int Trip::getAvailableSeatsCount() const {
    int count = 0;
    for (int i = 0; i < totalSeats; i++) {
        if (!seatsStatus[i]) {
            count++;
        }
    }
    return count;
}

bool Trip::isSeatBooked(int seatNo) const {
    if (seatNo < 1 || seatNo > totalSeats) {
        return true;
    }
    return seatsStatus[seatNo - 1];
}

bool Trip::bookSeat(int seatNo) {
    if (seatNo < 1 || seatNo > totalSeats || seatsStatus[seatNo - 1]) {
        return false;
    }
    seatsStatus[seatNo - 1] = true;
    return true;
}

bool Trip::cancelSeat(int seatNo) {
    if (seatNo < 1 || seatNo > totalSeats || !seatsStatus[seatNo - 1]) {
        return false;
    }
    seatsStatus[seatNo - 1] = false;
    return true;
}
