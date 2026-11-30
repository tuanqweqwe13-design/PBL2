#include "models/route/Route.h"
#include <iomanip>

Route::Route()
    : routeId(""), routeName(""), departure(""), destination(""),
      distanceKm(0.0), basePrice(0.0), routeType(BusType::CITY),
      departureTime("05:30"), arrivalTime("21:00") {}

Route::Route(const std::string& routeId, const std::string& routeName,
             const std::string& departure, const std::string& destination,
             double distanceKm, double basePrice, BusType routeType,
             const std::string& departureTime, const std::string& arrivalTime)
    : routeId(routeId), routeName(routeName), departure(departure),
      destination(destination), distanceKm(distanceKm), basePrice(basePrice),
      routeType(routeType), departureTime(departureTime), arrivalTime(arrivalTime) {}

Route::~Route() {}

std::string Route::getRouteId() const {
    return routeId;
}

void Route::setRouteId(const std::string& routeId) {
    this->routeId = routeId;
}

std::string Route::getRouteName() const {
    return routeName;
}

void Route::setRouteName(const std::string& routeName) {
    this->routeName = routeName;
}

std::string Route::getDeparture() const {
    return departure;
}

void Route::setDeparture(const std::string& departure) {
    this->departure = departure;
}

std::string Route::getDestination() const {
    return destination;
}

void Route::setDestination(const std::string& destination) {
    this->destination = destination;
}

double Route::getDistanceKm() const {
    return distanceKm;
}

void Route::setDistanceKm(double distanceKm) {
    this->distanceKm = distanceKm;
}

double Route::getBasePrice() const {
    return basePrice;
}

void Route::setBasePrice(double basePrice) {
    this->basePrice = basePrice;
}

BusType Route::getRouteType() const {
    return routeType;
}

void Route::setRouteType(BusType type) {
    this->routeType = type;
}

std::string Route::getDepartureTime() const {
    return departureTime;
}

void Route::setDepartureTime(const std::string& departureTime) {
    this->departureTime = departureTime;
}

std::string Route::getArrivalTime() const {
    return arrivalTime;
}

void Route::setArrivalTime(const std::string& arrivalTime) {
    this->arrivalTime = arrivalTime;
}

const std::vector<std::string>& Route::getOutboundStops() const {
    return outboundStops;
}

void Route::setOutboundStops(const std::vector<std::string>& stops) {
    this->outboundStops = stops;
}

const std::vector<std::string>& Route::getReturnStops() const {
    return returnStops;
}

void Route::setReturnStops(const std::vector<std::string>& stops) {
    this->returnStops = stops;
}

void Route::displayRoute() const {
    std::string typeStr = (routeType == BusType::CITY) ? "Nội đô DanaBus" : "Liên tỉnh liền kề";
    std::string timeStr = departureTime + " - " + arrivalTime;
    std::cout << std::left << std::setw(10) << routeId
              << std::setw(30) << routeName
              << std::setw(18) << departure
              << std::setw(18) << destination
              << std::setw(15) << timeStr
              << std::setw(10) << distanceKm
              << std::setw(12) << (long long)basePrice
              << std::setw(18) << typeStr << "\n";
}
