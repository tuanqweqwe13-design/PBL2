#include "models/person/Person.h"

Person::Person() : id(""), fullName(""), phoneNumber(""), email("") {}

Person::Person(const std::string& id, const std::string& fullName,
               const std::string& phoneNumber, const std::string& email)
    : id(id), fullName(fullName), phoneNumber(phoneNumber), email(email) {}

Person::~Person() {}

std::string Person::getId() const {
    return id;
}

void Person::setId(const std::string& id) {
    this->id = id;
}

std::string Person::getFullName() const {
    return fullName;
}

void Person::setFullName(const std::string& fullName) {
    this->fullName = fullName;
}

std::string Person::getPhoneNumber() const {
    return phoneNumber;
}

void Person::setPhoneNumber(const std::string& phoneNumber) {
    this->phoneNumber = phoneNumber;
}

std::string Person::getEmail() const {
    return email;
}

void Person::setEmail(const std::string& email) {
    this->email = email;
}
