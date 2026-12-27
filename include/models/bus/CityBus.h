#ifndef CITY_BUS_H
#define CITY_BUS_H

#include "Bus.h"

class CityBus : public Bus {
private:
    int seatingSeats;
    int standingSpaces;
    std::string routeId;

public:
    CityBus();
    CityBus(const std::string& busPlate, const std::string& driverName,
            int seatingSeats, int standingSpaces, const std::string& routeId);
    virtual ~CityBus();

    int getSeatingSeats() const;
    void setSeatingSeats(int seats);

    int getStandingSpaces() const;
    void setStandingSpaces(int spaces);

    std::string getRouteId() const;
    void setRouteId(const std::string& routeId);

    virtual std::string getSummary() const override;
};

#endif
