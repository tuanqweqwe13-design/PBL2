#ifndef TRIP_H
#define TRIP_H

#include <string>
#include <iostream>

const int MAX_SEATS = 50;

class Trip {
private:
    std::string tripId;
    std::string routeId;
    std::string busPlate;
    std::string departureDate;
    std::string departureTime;
    int totalSeats;
    bool seatsStatus[MAX_SEATS];

public:
    Trip();
    Trip(const std::string& tripId, const std::string& routeId,
         const std::string& busPlate, const std::string& departureDate,
         const std::string& departureTime, int totalSeats);
    ~Trip();

    std::string getTripId() const;
    void setTripId(const std::string& tripId);

    std::string getRouteId() const;
    void setRouteId(const std::string& routeId);

    std::string getBusPlate() const;
    void setBusPlate(const std::string& busPlate);

    std::string getDepartureDate() const;
    void setDepartureDate(const std::string& departureDate);

    std::string getDepartureTime() const;
    void setDepartureTime(const std::string& departureTime);

    int getTotalSeats() const;
    int getAvailableSeatsCount() const;

    bool isSeatBooked(int seatNo) const;
    bool bookSeat(int seatNo);
    bool cancelSeat(int seatNo);

    void displaySeatMap() const;
    void displayTripInfo() const;
};

#endif
