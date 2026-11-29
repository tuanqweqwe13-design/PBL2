#include "managers/BusManager.h"
#include <iostream>
#include <iomanip>

BusManager::BusManager() {}

BusManager::~BusManager() {
    for (int i = 0; i < busList.size(); i++) {
        delete busList[i];
    }
    busList.clear();
}

void BusManager::addBus(Bus* bus) {
    if (bus != nullptr) {
        busList.add(bus);
    }
}

bool BusManager::removeBus(const std::string& busPlate) {
    for (int i = 0; i < busList.size(); i++) {
        if (busList[i]->getBusPlate() == busPlate) {
            delete busList[i];
            return busList.removeAt(i);
        }
    }
    return false;
}

Bus* BusManager::findBus(const std::string& busPlate) const {
    for (int i = 0; i < busList.size(); i++) {
        if (busList[i]->getBusPlate() == busPlate) {
            return busList[i];
        }
    }
    return nullptr;
}

void BusManager::displayAllBuses() const {
    std::cout << "\n================= DANH SÁCH XE BUS ĐANG HOẠT ĐỘNG =================\n";
    if (busList.isEmpty()) {
        std::cout << "Chưa có dữ liệu xe bus trong hệ thống!\n";
        return;
    }
    for (int i = 0; i < busList.size(); i++) {
        busList[i]->displayBusInfo();
    }
    std::cout << "===================================================================\n";
}

void BusManager::displayBusesByType(BusType type) const {
    std::cout << "\n================= DANH SÁCH XE THEO PHÂN LOẠI =================\n";
    bool found = false;
    for (int i = 0; i < busList.size(); i++) {
        if (busList[i]->getType() == type) {
            busList[i]->displayBusInfo();
            found = true;
        }
    }
    if (!found) {
        std::cout << "Không tìm thấy xe phù hợp!\n";
    }
    std::cout << "===============================================================\n";
}

void BusManager::displayAllDrivers() const {
    std::cout << "\n======================== DANH SÁCH TÀI XẾ ========================\n";
    std::cout << std::left << std::setw(6) << "STT"
              << std::setw(25) << "Họ và tên tài xế"
              << std::setw(16) << "Biển số xe"
              << std::setw(20) << "Loại phương tiện" << "\n";
    std::cout << "------------------------------------------------------------------\n";

    if (busList.isEmpty()) {
        std::cout << "Chưa có dữ liệu tài xế!\n";
    } else {
        for (int i = 0; i < busList.size(); i++) {
            std::string tStr = (busList[i]->getType() == BusType::CITY) ? "Xe bus nội đô" : "Xe bus liên tỉnh";
            std::cout << std::left << std::setw(6) << (i + 1)
                      << std::setw(25) << busList[i]->getDriverName()
                      << std::setw(16) << busList[i]->getBusPlate()
                      << std::setw(20) << tStr << "\n";
        }
    }
    std::cout << "==================================================================\n";
}

LinkedList<Bus*>& BusManager::getBusList() {
    return busList;
}
