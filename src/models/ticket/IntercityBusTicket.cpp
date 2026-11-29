#include "models/ticket/IntercityBusTicket.h"
#include <iomanip>

IntercityBusTicket::IntercityBusTicket()
    : Ticket("", "", "", "", 0.0), tripId(""), seatNumber(0),
      pickupStation(""), dropoffStation(""), extraLuggageFee(0.0) {}

IntercityBusTicket::IntercityBusTicket(const std::string& ticketId, const std::string& passengerName,
                                       const std::string& passengerPhone, const std::string& bookingDate,
                                       double basePrice, const std::string& tripId, int seatNumber,
                                       const std::string& pickupStation, const std::string& dropoffStation,
                                       double extraLuggageFee)
    : Ticket(ticketId, passengerName, passengerPhone, bookingDate, basePrice),
      tripId(tripId), seatNumber(seatNumber), pickupStation(pickupStation),
      dropoffStation(dropoffStation), extraLuggageFee(extraLuggageFee) {}

IntercityBusTicket::~IntercityBusTicket() {}

std::string IntercityBusTicket::getTripId() const {
    return tripId;
}

void IntercityBusTicket::setTripId(const std::string& tripId) {
    this->tripId = tripId;
}

int IntercityBusTicket::getSeatNumber() const {
    return seatNumber;
}

void IntercityBusTicket::setSeatNumber(int seatNo) {
    this->seatNumber = seatNo;
}

std::string IntercityBusTicket::getPickupStation() const {
    return pickupStation;
}

void IntercityBusTicket::setPickupStation(const std::string& station) {
    this->pickupStation = station;
}

std::string IntercityBusTicket::getDropoffStation() const {
    return dropoffStation;
}

void IntercityBusTicket::setDropoffStation(const std::string& station) {
    this->dropoffStation = station;
}

double IntercityBusTicket::getExtraLuggageFee() const {
    return extraLuggageFee;
}

void IntercityBusTicket::setExtraLuggageFee(double fee) {
    this->extraLuggageFee = fee;
}

double IntercityBusTicket::calculateFinalPrice() const {
    return basePrice + extraLuggageFee;
}

void IntercityBusTicket::printTicket() const {
    std::cout << "\n======================================================\n";
    std::cout << "      VÉ XE BUS LIÊN TỈNH LIỀN KỀ (ĐÀ NẴNG - HUẾ/QN)  \n";
    std::cout << "======================================================\n";
    std::cout << " Mã vé          : " << ticketId << "\n";
    std::cout << " Mã chuyến xe   : " << tripId << "\n";
    std::cout << " Vị trí ghế     : SỐ " << (seatNumber < 10 ? "0" : "") << seatNumber << "\n";
    std::cout << " Hành khách     : " << passengerName << "\n";
    std::cout << " Số điện thoại  : " << passengerPhone << "\n";
    std::cout << " Bến đón        : " << pickupStation << "\n";
    std::cout << " Bến trả        : " << dropoffStation << "\n";
    std::cout << " Ngày đặt vé    : " << bookingDate << "\n";
    std::cout << " Giá vé gốc     : " << (long long)basePrice << " VNĐ\n";
    if (extraLuggageFee > 0) {
        std::cout << " Phụ phí hành lý: " << (long long)extraLuggageFee << " VNĐ\n";
    }
    std::cout << " Tổng thanh toán: " << (long long)calculateFinalPrice() << " VNĐ\n";
    std::cout << " Trạng thái     : " << (status == TicketStatus::PAID ? "ĐÃ THANH TOÁN" : "ĐÃ HỦY") << "\n";
    std::cout << "======================================================\n";
}
