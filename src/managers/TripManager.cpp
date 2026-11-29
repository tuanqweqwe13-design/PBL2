#include "managers/TripManager.h"
#include <iostream>
#include <iomanip>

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

void TripManager::displayAllTrips() const {
    std::cout << "\n======================== DANH SÁCH CHUYẾN XE LIÊN TỈNH ========================\n";
    std::cout << std::left << std::setw(12) << "Mã chuyến"
              << std::setw(10) << "Mã tuyến"
              << std::setw(14) << "Biển số xe"
              << std::setw(14) << "Ngày chạy"
              << std::setw(10) << "Giờ chạy"
              << std::setw(12) << "Ghế trống" << "\n";
    std::cout << "--------------------------------------------------------------------------------\n";

    if (tripList.isEmpty()) {
        std::cout << "Chưa có chuyến xe nào trong hệ thống!\n";
    } else {
        for (int i = 0; i < tripList.size(); i++) {
            tripList[i].displayTripInfo();
        }
    }
    std::cout << "================================================================================\n";
}

void TripManager::searchTrips(const std::string& departure, const std::string& destination, const std::string& date) const {
    std::cout << "\n>>> KẾT QUẢ TÌM KIẾM CHUYẾN XE (" << departure << " -> " << destination << " ngày " << date << ") <<<\n";
    std::cout << std::left << std::setw(12) << "Mã chuyến"
              << std::setw(10) << "Mã tuyến"
              << std::setw(14) << "Biển số xe"
              << std::setw(14) << "Ngày chạy"
              << std::setw(10) << "Giờ chạy"
              << std::setw(12) << "Ghế trống" << "\n";
    std::cout << "--------------------------------------------------------------------------------\n";

    bool found = false;
    for (int i = 0; i < tripList.size(); i++) {
        if (tripList[i].getDepartureDate() == date) {
            tripList[i].displayTripInfo();
            found = true;
        }
    }

    if (!found) {
        std::cout << "Không tìm thấy chuyến xe nào trong ngày đã chọn!\n";
    }
    std::cout << "--------------------------------------------------------------------------------\n";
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

void TripManager::displayOccupancyReport() const {
    std::cout << "\n==================== BÁO CÁO TỶ LỆ LẤP ĐẦY CÁC CHUYẾN XE ====================\n";
    std::cout << std::left << std::setw(12) << "Mã chuyến"
              << std::setw(10) << "Mã tuyến"
              << std::setw(12) << "Ngày"
              << std::setw(8) << "Giờ"
              << std::setw(12) << "Tổng ghế"
              << std::setw(12) << "Đã đặt"
              << std::setw(14) << "Lấp đầy (%)" << "\n";
    std::cout << "------------------------------------------------------------------------------\n";

    if (tripList.isEmpty()) {
        std::cout << "Chưa có dữ liệu chuyến xe!\n";
    } else {
        for (int i = 0; i < tripList.size(); i++) {
            int total = tripList[i].getTotalSeats();
            int booked = total - tripList[i].getAvailableSeatsCount();
            double rate = (total > 0) ? ((double)booked / total * 100.0) : 0.0;

            std::cout << std::left << std::setw(12) << tripList[i].getTripId()
                      << std::setw(10) << tripList[i].getRouteId()
                      << std::setw(12) << tripList[i].getDepartureDate()
                      << std::setw(8) << tripList[i].getDepartureTime()
                      << std::setw(12) << total
                      << std::setw(12) << booked
                      << std::fixed << std::setprecision(1) << std::setw(14) << rate << "\n";
        }
    }
    std::cout << "==============================================================================\n";
}

LinkedList<Trip>& TripManager::getTripList() {
    return tripList;
}
