#ifndef ROUTE_H
#define ROUTE_H

#include <string>
#include <vector>
#include <iostream>
#include "../bus/Bus.h"

class Route {
private:
    std::string routeId;
    std::string routeName;
    std::string departure;
    std::string destination;
    double distanceKm;
    double basePrice;
    BusType routeType;
    std::string departureTime;
    std::string arrivalTime;
    std::vector<std::string> outboundStops;
    std::vector<std::string> returnStops;

public:
    Route();
    Route(const std::string& routeId, const std::string& routeName,
          const std::string& departure, const std::string& destination,
          double distanceKm, double basePrice, BusType routeType,
          const std::string& departureTime = "05:30",
          const std::string& arrivalTime = "21:00");
    ~Route();

    std::string getRouteId() const;
    void setRouteId(const std::string& routeId);

    std::string getRouteName() const;
    void setRouteName(const std::string& routeName);

    std::string getDeparture() const;
    void setDeparture(const std::string& departure);

    std::string getDestination() const;
    void setDestination(const std::string& destination);

    double getDistanceKm() const;
    void setDistanceKm(double distanceKm);

    double getBasePrice() const;
    void setBasePrice(double basePrice);

    BusType getRouteType() const;
    void setRouteType(BusType type);

    std::string getDepartureTime() const;
    void setDepartureTime(const std::string& depTime);

    std::string getArrivalTime() const;
    void setArrivalTime(const std::string& arrTime);

    const std::vector<std::string>& getOutboundStops() const;
    void setOutboundStops(const std::vector<std::string>& stops);

    const std::vector<std::string>& getReturnStops() const;
    void setReturnStops(const std::vector<std::string>& stops);

    // Thuộc tính tiện ích
    std::string getStartTime() const { return getDepartureTime(); }
    void setStartTime(const std::string& t) { setDepartureTime(t); }
    std::string getEndTime() const { return getArrivalTime(); }
    void setEndTime(const std::string& t) { setArrivalTime(t); }

    void displayRoute() const;
};

#endif
