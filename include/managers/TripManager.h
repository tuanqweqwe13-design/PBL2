#ifndef TRIP_MANAGER_H
#define TRIP_MANAGER_H

#include "../models/route/Trip.h"
#include "../core/LinkedList.h"

class TripManager {
private:
    LinkedList<Trip> tripList;

public:
    TripManager();
    ~TripManager();

    void addTrip(const Trip& trip);
    bool removeTrip(const std::string& tripId);
    Trip* findTrip(const std::string& tripId);

    Trip* getMostBookedTrip();
    Trip* getLeastBookedTrip();
    Trip* getHighestOccupancyTrip(double& outRate);
    Trip* getLowestOccupancyTrip(double& outRate);

    LinkedList<Trip>& getTripList();
    const LinkedList<Trip>& getTripList() const;
};

#endif
