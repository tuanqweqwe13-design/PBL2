#include "managers/RouteManager.h"
#include <iostream>
#include <iomanip>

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

void RouteManager::displayAllRoutes() const {
    std::cout << "\n=================================== DANH SÁCH TUYẾN XE BUS ===================================\n";
    std::cout << std::left << std::setw(10) << "Mã tuyến"
              << std::setw(30) << "Tên tuyến"
              << std::setw(18) << "Điểm đi"
              << std::setw(18) << "Điểm đến"
              << std::setw(15) << "Giờ chạy"
              << std::setw(10) << "Cự ly(km)"
              << std::setw(12) << "Giá sàn"
              << std::setw(18) << "Phân loại" << "\n";
    std::cout << "----------------------------------------------------------------------------------------------------\n";

    if (routeList.isEmpty()) {
        std::cout << "Chưa có tuyến xe nào trong hệ thống!\n";
    } else {
        for (int i = 0; i < routeList.size(); i++) {
            routeList[i].displayRoute();
        }
    }
    std::cout << "====================================================================================================\n";
}

void RouteManager::displayRoutesByType(BusType type) const {
    std::string typeTitle = (type == BusType::CITY) ? "NỘI ĐÔ DANABUS" : "LIÊN TỈNH LIỀN KỀ";
    std::cout << "\n============================= DANH SÁCH TUYẾN XE: " << typeTitle << " =============================\n";
    std::cout << std::left << std::setw(10) << "Mã tuyến"
              << std::setw(30) << "Tên tuyến"
              << std::setw(18) << "Điểm đi"
              << std::setw(18) << "Điểm đến"
              << std::setw(15) << "Giờ chạy"
              << std::setw(10) << "Cự ly(km)"
              << std::setw(12) << "Giá sàn"
              << std::setw(18) << "Phân loại" << "\n";
    std::cout << "----------------------------------------------------------------------------------------------------\n";

    bool found = false;
    for (int i = 0; i < routeList.size(); i++) {
        if (routeList[i].getRouteType() == type) {
            routeList[i].displayRoute();
            found = true;
        }
    }
    if (!found) {
        std::cout << "Không có tuyến nào phù hợp!\n";
    }
    std::cout << "====================================================================================\n";
}

LinkedList<Route>& RouteManager::getRouteList() {
    return routeList;
}
