#include "models/person/Staff.h"
#include <iomanip>

Staff::Staff()
    : Person(), staffId(""), username(""), password(""), role(StaffRole::TICKET_CLERK) {}

Staff::Staff(const std::string& id, const std::string& fullName,
             const std::string& phoneNumber, const std::string& email,
             const std::string& staffId, const std::string& username,
             const std::string& password, StaffRole role)
    : Person(id, fullName, phoneNumber, email), staffId(staffId),
      username(username), password(password), role(role) {}

Staff::~Staff() {}

std::string Staff::getStaffId() const {
    return staffId;
}

void Staff::setStaffId(const std::string& staffId) {
    this->staffId = staffId;
}

std::string Staff::getUsername() const {
    return username;
}

void Staff::setUsername(const std::string& username) {
    this->username = username;
}

bool Staff::checkPassword(const std::string& pwd) const {
    return this->password == pwd;
}

void Staff::setPassword(const std::string& password) {
    this->password = password;
}

StaffRole Staff::getRole() const {
    return role;
}

void Staff::setRole(StaffRole role) {
    this->role = role;
}

void Staff::displayInfo() const {
    std::string roleStr = (role == StaffRole::ADMIN) ? "Admin" : "Nhan vien ban ve";
    std::cout << std::left << std::setw(10) << staffId
              << std::setw(25) << fullName
              << std::setw(15) << phoneNumber
              << std::setw(15) << username
              << std::setw(15) << roleStr << "\n";
}
