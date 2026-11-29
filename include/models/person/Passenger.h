#ifndef PASSENGER_H
#define PASSENGER_H

#include "Person.h"

enum class PassengerCategory {
    NORMAL,
    STUDENT,
    ELDERLY
};

class Passenger : public Person {
private:
    PassengerCategory category;
    std::string studentCardId;

public:
    Passenger();
    Passenger(const std::string& id, const std::string& fullName,
              const std::string& phoneNumber, const std::string& email,
              PassengerCategory category, const std::string& studentCardId = "");
    virtual ~Passenger();

    PassengerCategory getCategory() const;
    void setCategory(PassengerCategory category);

    std::string getStudentCardId() const;
    void setStudentCardId(const std::string& studentCardId);

    double getDiscountRate() const;
    virtual void displayInfo() const override;
};

#endif
