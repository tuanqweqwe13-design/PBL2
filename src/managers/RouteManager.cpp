#include "managers/RouteManager.h"

RouteManager::RouteManager() {}

RouteManager::~RouteManager() {
    routeList.clear();
}

void RouteManager::addRoute(const Route& route) {
    routeList.add(route);
}

bool RouteManager::removeRoute(const std::string& routeId) {
    for (int i = 0; i < routeList.size(); i++) {
        if (routeList[i].getRouteId() == routeId) {
            return routeList.removeAt(i);
        }
    }
    return false;
}

Route* RouteManager::findRoute(const std::string& routeId) {
    for (int i = 0; i < routeList.size(); i++) {
        if (routeList[i].getRouteId() == routeId) {
            return &(routeList[i]);
        }
    }
    return nullptr;
}

LinkedList<Route>& RouteManager::getRouteList() {
    return routeList;
}

const LinkedList<Route>& RouteManager::getRouteList() const {
    return routeList;
}
