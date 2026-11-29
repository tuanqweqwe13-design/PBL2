#ifndef ROUTE_MANAGER_H
#define ROUTE_MANAGER_H

#include "../models/route/Route.h"
#include "../core/LinkedList.h"

class RouteManager {
private:
    LinkedList<Route> routeList;

public:
    RouteManager();
    ~RouteManager();

    void addRoute(const Route& route);
    bool removeRoute(const std::string& routeId);
    Route* findRoute(const std::string& routeId);
    void displayAllRoutes() const;
    void displayRoutesByType(BusType type) const;

    LinkedList<Route>& getRouteList();
};

#endif
