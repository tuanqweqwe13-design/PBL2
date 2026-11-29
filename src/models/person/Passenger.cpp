#include "models/person/Passenger.h"
#include <iomanip>

Passenger::Passenger()
    : Person(), category(PassengerCategory::NORMAL), studentCardId("") {}

Passenger::Passenger(const std::string& id, const std::string& fullName,
                     const std::string& phoneNumber, const std::string& email,
                     PassengerCategory category, const std::string& studentCardId)
    : Person(id, fullName, phoneNumber, email), category(category), studentCardId(studentCardId) {}

Passenger::~Passenger() {}

PassengerCategory Passenger::getCategory() const {
    return category;
}

void Passenger::setCategory(PassengerCategory category) {
    this->category = category;
}

std::string Passenger::getStudentCardId() const {
    return studentCardId;
}

void Passenger::setStudentCardId(const std::string& studentCardId) {
    this->studentCardId = studentCardId;
}

double Passenger::getDiscountRate() const {
    switch (category) {
        case PassengerCategory::STUDENT:
            return 0.5;
        case PassengerCategory::ELDERLY:
            return 0.5;
        case PassengerCategory::NORMAL:
        default:
            return 0.0;
    }
}

void Passenger::displayInfo() const {
    std::string catStr = "Khach thuong";
    if (category == PassengerCategory::STUDENT) {
        catStr = "Hoc sinh/Sinh vien (" + studentCardId + ")";
    } else if (category == PassengerCategory::ELDERLY) {
        catStr = "Nguoi cao tuoi";
    }

    std::cout << std::left << std::setw(12) << id
              << std::setw(25) << fullName
              << std::setw(15) << phoneNumber
              << std::setw(25) << email
              << std::setw(20) << catStr << "\n";
}
