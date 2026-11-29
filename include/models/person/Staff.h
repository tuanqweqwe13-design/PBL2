#ifndef STAFF_H
#define STAFF_H

#include "Person.h"

enum class StaffRole {
    ADMIN,
    TICKET_CLERK
};

class Staff : public Person {
private:
    std::string staffId;
    std::string username;
    std::string password;
    StaffRole role;

public:
    Staff();
    Staff(const std::string& id, const std::string& fullName,
          const std::string& phoneNumber, const std::string& email,
          const std::string& staffId, const std::string& username,
          const std::string& password, StaffRole role);
    virtual ~Staff();

    std::string getStaffId() const;
    void setStaffId(const std::string& staffId);

    std::string getUsername() const;
    void setUsername(const std::string& username);

    bool checkPassword(const std::string& pwd) const;
    void setPassword(const std::string& password);

    StaffRole getRole() const;
    void setRole(StaffRole role);

    virtual void displayInfo() const override;
};

#endif
