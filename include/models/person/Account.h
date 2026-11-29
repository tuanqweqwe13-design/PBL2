#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>

enum class UserRole {
    ADMIN,
    STAFF,
    USER
};

class Account {
private:
    std::string username;
    std::string password;
    UserRole role;
    std::string fullName;
    std::string gender;
    std::string birthDate;
    std::string phone;

public:
    Account();
    Account(const std::string& username, const std::string& password, UserRole role,
            const std::string& fullName = "", const std::string& gender = "",
            const std::string& birthDate = "", const std::string& phone = "");
    ~Account();

    std::string getUsername() const;
    void setUsername(const std::string& u);

    std::string getPassword() const;
    void setPassword(const std::string& p);

    bool checkPassword(const std::string& p) const;

    UserRole getRole() const;
    void setRole(UserRole r);

    std::string getRoleString() const;
    std::string getRoleVietnamese() const;
    static UserRole parseRole(const std::string& str);

    std::string getFullName() const;
    void setFullName(const std::string& name);

    std::string getGender() const;
    void setGender(const std::string& g);

    std::string getBirthDate() const;
    void setBirthDate(const std::string& dob);

    std::string getPhone() const;
    void setPhone(const std::string& p);

    static bool isValidPhone(const std::string& phone);
    static bool validatePhone(const std::string& phone, std::string* errorMsg = nullptr);
    static bool isValidBirthDate(const std::string& dob, std::string* normalizedOut = nullptr);
    static bool validateBirthDate(const std::string& dob, std::string* errorMsg = nullptr);
};

#endif
