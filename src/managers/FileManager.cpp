#include "managers/FileManager.h"
#include "models/bus/CityBus.h"
#include "models/bus/IntercityBus.h"
#include "models/ticket/CityBusTicket.h"
#include "models/ticket/IntercityBusTicket.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

static std::vector<std::string> splitStops(const std::string& raw) {
    std::vector<std::string> result;
    std::stringstream ss(raw);
    std::string item;
    while (std::getline(ss, item, ';')) {
        if (!item.empty()) {
            result.push_back(item);
        }
    }
    return result;
}

static std::string joinStops(const std::vector<std::string>& stops) {
    std::string out;
    for (size_t i = 0; i < stops.size(); i++) {
        if (i > 0) out += ";";
        out += stops[i];
    }
    return out;
}

void FileManager::loadRoutes(RouteManager& routeMgr, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::vector<std::string> tokens;
        std::string tok;
        while (std::getline(ss, tok, '|')) {
            tokens.push_back(tok);
        }

        if (tokens.size() >= 7) {
            std::string routeId = tokens[0];
            std::string routeName = tokens[1];
            std::string departure = tokens[2];
            std::string destination = tokens[3];
            double dist = std::stod(tokens[4]);
            double price = std::stod(tokens[5]);
            BusType bType = (std::stoi(tokens[6]) == 0) ? BusType::CITY : BusType::INTERCITY;

            std::string depTime = (bType == BusType::CITY) ? "05:30" : "06:00";
            std::string arrTime = (bType == BusType::CITY) ? "21:00" : "18:00";

            if (tokens.size() >= 9) {
                depTime = tokens[7];
                arrTime = tokens[8];
            }

            Route r(routeId, routeName, departure, destination, dist, price, bType, depTime, arrTime);
            if (tokens.size() >= 10 && !tokens[9].empty()) {
                r.setOutboundStops(splitStops(tokens[9]));
            }
            if (tokens.size() >= 11 && !tokens[10].empty()) {
                r.setReturnStops(splitStops(tokens[10]));
            }
            routeMgr.addRoute(r);
        }
    }
    file.close();
}

void FileManager::saveRoutes(const RouteManager& routeMgr, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    const LinkedList<Route>& list = const_cast<RouteManager&>(routeMgr).getRouteList();
    for (int i = 0; i < list.size(); i++) {
        file << list[i].getRouteId() << "|"
             << list[i].getRouteName() << "|"
             << list[i].getDeparture() << "|"
             << list[i].getDestination() << "|"
             << list[i].getDistanceKm() << "|"
             << list[i].getBasePrice() << "|"
             << (list[i].getRouteType() == BusType::CITY ? 0 : 1) << "|"
             << list[i].getDepartureTime() << "|"
             << list[i].getArrivalTime();
        if (!list[i].getOutboundStops().empty() || !list[i].getReturnStops().empty()) {
            file << "|" << joinStops(list[i].getOutboundStops())
                 << "|" << joinStops(list[i].getReturnStops());
        }
        file << "\n";
    }
    file.close();
}

void FileManager::loadBuses(BusManager& busMgr, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string kind;
        std::getline(ss, kind, '|');

        if (kind == "CITY") {
            std::string plate, driver, seatStr, standStr, routeId;
            if (std::getline(ss, plate, '|') &&
                std::getline(ss, driver, '|') &&
                std::getline(ss, seatStr, '|') &&
                std::getline(ss, standStr, '|') &&
                std::getline(ss, routeId)) {

                int seats = std::stoi(seatStr);
                int stands = std::stoi(standStr);
                busMgr.addBus(new CityBus(plate, driver, seats, stands, routeId));
            }
        } else if (kind == "INTERCITY") {
            std::string plate, driver, seatStr, acStr, luggageStr;
            if (std::getline(ss, plate, '|') &&
                std::getline(ss, driver, '|') &&
                std::getline(ss, seatStr, '|') &&
                std::getline(ss, acStr, '|') &&
                std::getline(ss, luggageStr)) {

                int seats = std::stoi(seatStr);
                bool hasAC = (acStr == "1");
                bool hasLuggage = (luggageStr == "1");
                busMgr.addBus(new IntercityBus(plate, driver, seats, hasAC, hasLuggage));
            }
        }
    }
    file.close();
}

void FileManager::saveBuses(const BusManager& busMgr, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    const LinkedList<Bus*>& list = const_cast<BusManager&>(busMgr).getBusList();
    for (int i = 0; i < list.size(); i++) {
        Bus* b = list[i];
        if (b->getType() == BusType::CITY) {
            CityBus* cb = dynamic_cast<CityBus*>(b);
            if (cb) {
                file << "CITY|" << cb->getBusPlate() << "|"
                     << cb->getDriverName() << "|"
                     << cb->getSeatingSeats() << "|"
                     << cb->getStandingSpaces() << "|"
                     << cb->getRouteId() << "\n";
            }
        } else {
            IntercityBus* ib = dynamic_cast<IntercityBus*>(b);
            if (ib) {
                file << "INTERCITY|" << ib->getBusPlate() << "|"
                     << ib->getDriverName() << "|"
                     << ib->getTotalSeats() << "|"
                     << (ib->getHasAirConditioner() ? "1" : "0") << "|"
                     << (ib->getHasLuggageCompartment() ? "1" : "0") << "\n";
            }
        }
    }
    file.close();
}

void FileManager::loadTrips(TripManager& tripMgr, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string tripId, routeId, busPlate, date, time, totalSeatsStr, seatStatusStr;

        if (std::getline(ss, tripId, '|') &&
            std::getline(ss, routeId, '|') &&
            std::getline(ss, busPlate, '|') &&
            std::getline(ss, date, '|') &&
            std::getline(ss, time, '|') &&
            std::getline(ss, totalSeatsStr, '|') &&
            std::getline(ss, seatStatusStr)) {

            int totalSeats = std::stoi(totalSeatsStr);
            Trip trip(tripId, routeId, busPlate, date, time, totalSeats);

            for (size_t i = 0; i < seatStatusStr.length() && (int)i < totalSeats; i++) {
                if (seatStatusStr[i] == '1') {
                    trip.bookSeat((int)i + 1);
                }
            }
            tripMgr.addTrip(trip);
        }
    }
    file.close();
}

void FileManager::saveTrips(const TripManager& tripMgr, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    const LinkedList<Trip>& list = const_cast<TripManager&>(tripMgr).getTripList();
    for (int i = 0; i < list.size(); i++) {
        const Trip& t = list[i];
        file << t.getTripId() << "|"
             << t.getRouteId() << "|"
             << t.getBusPlate() << "|"
             << t.getDepartureDate() << "|"
             << t.getDepartureTime() << "|"
             << t.getTotalSeats() << "|";

        for (int s = 1; s <= t.getTotalSeats(); s++) {
            file << (t.isSeatBooked(s) ? '1' : '0');
        }
        file << "\n";
    }
    file.close();
}

void FileManager::loadTickets(TicketManager& ticketMgr, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string kind;
        std::getline(ss, kind, '|');

        if (kind == "CITY") {
            std::vector<std::string> tokens;
            std::string tok;
            while (std::getline(ss, tok, '|')) {
                tokens.push_back(tok);
            }

            if (tokens.size() >= 8) {
                std::string tId = tokens[0];
                std::string name = tokens[1];
                std::string phone = tokens[2];
                std::string date = tokens[3];
                double basePrice = std::stod(tokens[4]);
                TicketStatus st = (tokens[5] == "PAID") ? TicketStatus::PAID : TicketStatus::CANCELLED;
                int rawType = std::stoi(tokens[6]);
                if (rawType < 0 || rawType > 2) rawType = 0;
                CityTicketType cType = static_cast<CityTicketType>(rawType);
                std::string rId = (cType == CityTicketType::MONTHLY_INTER_ROUTE) ? "ALL" : tokens[7];
                std::string expDate = (tokens.size() > 8) ? tokens[8] : "";
                if (expDate.empty() && !date.empty()) {
                    expDate = CityBusTicket::calculateExpiryDate(date, cType);
                }

                std::string depTime = "05:30";
                std::string arrTime = "21:00";
                if (tokens.size() >= 11) {
                    depTime = tokens[9];
                    arrTime = tokens[10];
                }
                int scanCount = 0;
                if (tokens.size() >= 12 && !tokens[11].empty()) {
                    try { scanCount = std::stoi(tokens[11]); } catch (...) { scanCount = 0; }
                }

                CityBusTicket* ct = new CityBusTicket(tId, name, phone, date, basePrice, cType, rId, expDate, depTime, arrTime, scanCount);
                ct->setStatus(st);
                ticketMgr.addTicket(ct);
            }
        } else if (kind == "INTERCITY") {
            std::string tId, name, phone, date, basePriceStr, statusStr, trId, seatStr, pickup, dropoff, feeStr;
            if (std::getline(ss, tId, '|') &&
                std::getline(ss, name, '|') &&
                std::getline(ss, phone, '|') &&
                std::getline(ss, date, '|') &&
                std::getline(ss, basePriceStr, '|') &&
                std::getline(ss, statusStr, '|') &&
                std::getline(ss, trId, '|') &&
                std::getline(ss, seatStr, '|') &&
                std::getline(ss, pickup, '|') &&
                std::getline(ss, dropoff, '|') &&
                std::getline(ss, feeStr)) {

                double basePrice = std::stod(basePriceStr);
                int seatNo = std::stoi(seatStr);
                double fee = std::stod(feeStr);
                TicketStatus st = (statusStr == "PAID") ? TicketStatus::PAID : TicketStatus::CANCELLED;

                IntercityBusTicket* it = new IntercityBusTicket(tId, name, phone, date, basePrice, trId, seatNo, pickup, dropoff, fee);
                it->setStatus(st);
                ticketMgr.addTicket(it);
            }
        }
    }
    file.close();
}

void FileManager::saveTickets(const TicketManager& ticketMgr, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    const LinkedList<Ticket*>& list = const_cast<TicketManager&>(ticketMgr).getTicketList();
    for (int i = 0; i < list.size(); i++) {
        Ticket* t = list[i];
        CityBusTicket* ct = dynamic_cast<CityBusTicket*>(t);
        if (ct) {
            file << "CITY|"
                 << ct->getTicketId() << "|"
                 << ct->getPassengerName() << "|"
                 << ct->getPassengerPhone() << "|"
                 << ct->getBookingDate() << "|"
                 << ct->getBasePrice() << "|"
                 << (ct->getStatus() == TicketStatus::PAID ? "PAID" : "CANCELLED") << "|"
                 << static_cast<int>(ct->getTicketType()) << "|"
                 << ct->getRouteId() << "|"
                 << ct->getExpiryDate() << "|"
                 << ct->getDepartureTime() << "|"
                 << ct->getArrivalTime() << "|"
                 << ct->getScanCount() << "\n";
        } else {
            IntercityBusTicket* it = dynamic_cast<IntercityBusTicket*>(t);
            if (it) {
                file << "INTERCITY|"
                     << it->getTicketId() << "|"
                     << it->getPassengerName() << "|"
                     << it->getPassengerPhone() << "|"
                     << it->getBookingDate() << "|"
                     << it->getBasePrice() << "|"
                     << (it->getStatus() == TicketStatus::PAID ? "PAID" : "CANCELLED") << "|"
                     << it->getTripId() << "|"
                     << it->getSeatNumber() << "|"
                     << it->getPickupStation() << "|"
                     << it->getDropoffStation() << "|"
                     << it->getExtraLuggageFee() << "\n";
            }
        }
    }
    file.close();
}

void FileManager::loadAccounts(AccountManager& accMgr, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::vector<std::string> tokens;
        std::string tok;
        while (std::getline(ss, tok, '|')) {
            tokens.push_back(tok);
        }

        if (tokens.size() >= 3) {
            std::string username = tokens[0];
            std::string password = tokens[1];
            UserRole role = Account::parseRole(tokens[2]);
            std::string fullName = (tokens.size() > 3) ? tokens[3] : "";
            std::string gender = (tokens.size() > 4) ? tokens[4] : "";
            std::string birthDate = (tokens.size() > 5) ? tokens[5] : "";
            std::string phone = (tokens.size() > 6) ? tokens[6] : "";

            PassengerCategory pCat = PassengerCategory::NORMAL;
            PriorityStatus pStatus = PriorityStatus::NONE;
            std::string frontImg = (tokens.size() > 9) ? tokens[9] : "";
            std::string backImg = (tokens.size() > 10) ? tokens[10] : "";
            std::string priorityExp = (tokens.size() > 11) ? tokens[11] : "";

            if (tokens.size() > 7 && !tokens[7].empty()) {
                try {
                    int rawCat = std::stoi(tokens[7]);
                    if (rawCat == 1) pCat = PassengerCategory::STUDENT;
                    else if (rawCat == 2) pCat = PassengerCategory::ELDERLY;
                } catch (...) {}
            }
            if (tokens.size() > 8 && !tokens[8].empty()) {
                try {
                    int rawSt = std::stoi(tokens[8]);
                    if (rawSt >= 0 && rawSt <= 3) pStatus = static_cast<PriorityStatus>(rawSt);
                } catch (...) {}
            }

            accMgr.addAccount(Account(username, password, role, fullName, gender, birthDate, phone,
                                      pCat, pStatus, frontImg, backImg, priorityExp));
        }
    }
    file.close();
}

void FileManager::saveAccounts(const AccountManager& accMgr, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    const LinkedList<Account>& list = const_cast<AccountManager&>(accMgr).getAccountList();
    for (int i = 0; i < list.size(); i++) {
        file << list[i].getUsername() << "|"
             << list[i].getPassword() << "|"
             << list[i].getRoleString() << "|"
             << list[i].getFullName() << "|"
             << list[i].getGender() << "|"
             << list[i].getBirthDate() << "|"
             << list[i].getPhone() << "|"
             << static_cast<int>(list[i].getPriorityCategory()) << "|"
             << static_cast<int>(list[i].getPriorityStatus()) << "|"
             << list[i].getFrontImagePath() << "|"
             << list[i].getBackImagePath() << "|"
             << list[i].getPriorityExpiryDate() << "\n";
    }
    file.close();
}
