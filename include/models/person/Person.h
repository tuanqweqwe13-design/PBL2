#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <iostream>

class Person {
protected:
    std::string id;
    std::string fullName;
    std::string phoneNumber;
    std::string email;

public:
    Person();
    Person(const std::string& id, const std::string& fullName,
           const std::string& phoneNumber, const std::string& email);
    virtual ~Person();

    std::string getId() const;
    void setId(const std::string& id);

    std::string getFullName() const;
    void setFullName(const std::string& fullName);

    std::string getPhoneNumber() const;
    void setPhoneNumber(const std::string& phoneNumber);

    std::string getEmail() const;
    void setEmail(const std::string& email);

    virtual void displayInfo() const = 0;
};

#endif
