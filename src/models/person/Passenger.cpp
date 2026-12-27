#include "models/person/Passenger.h"
#include "core/PricingConstants.h"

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
            return BusPricing::PRIORITY_DISCOUNT_RATE;
        case PassengerCategory::ELDERLY:
            return BusPricing::PRIORITY_DISCOUNT_RATE;
        case PassengerCategory::NORMAL:
        default:
            return 0.0;
    }
}

std::string Passenger::getSummary() const {
    std::string catStr = "Khach thuong";
    if (category == PassengerCategory::STUDENT) {
        catStr = "Hoc sinh/Sinh vien (" + studentCardId + ")";
    } else if (category == PassengerCategory::ELDERLY) {
        catStr = "Nguoi cao tuoi";
    }
    return id + " | " + fullName + " | " + catStr;
}
