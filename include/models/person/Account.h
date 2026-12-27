#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include "Passenger.h"

enum class UserRole {
    ADMIN,
    STAFF,
    USER
};

enum class PriorityStatus {
    NONE = 0,
    PENDING = 1,
    APPROVED = 2,
    REJECTED = 3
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
    PassengerCategory priorityCategory;
    PriorityStatus priorityStatus;
    std::string frontImagePath;
    std::string backImagePath;
    std::string priorityExpiryDate;

public:
    Account();
    Account(const std::string& username, const std::string& password, UserRole role,
            const std::string& fullName = "", const std::string& gender = "",
            const std::string& birthDate = "", const std::string& phone = "",
            PassengerCategory priorityCategory = PassengerCategory::NORMAL,
            PriorityStatus priorityStatus = PriorityStatus::NONE,
            const std::string& frontImagePath = "",
            const std::string& backImagePath = "",
            const std::string& priorityExpiryDate = "");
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

    PassengerCategory getPriorityCategory() const;
    void setPriorityCategory(PassengerCategory cat);

    PriorityStatus getPriorityStatus() const;
    void setPriorityStatus(PriorityStatus st);

    std::string getFrontImagePath() const;
    void setFrontImagePath(const std::string& path);

    std::string getBackImagePath() const;
    void setBackImagePath(const std::string& path);

    std::string getPriorityExpiryDate() const;
    void setPriorityExpiryDate(const std::string& exp);

    /// Kiểm tra ngày hết hạn ưu tiên so với ngày hệ thống
    bool isPriorityExpired() const;
    /// Trả true nếu là USER, đã duyệt APPROVED và chưa hết hạn
    bool isPriorityApproved() const;
    /// Trả tỷ lệ giảm giá (0.5 nếu hợp lệ, 0.0 nếu không)
    double getDiscountRate() const;
    std::string getPriorityCategoryLabel() const;
    std::string getPriorityStatusLabel() const;

    static bool isValidPhone(const std::string& phone);
    static bool validatePhone(const std::string& phone, std::string* errorMsg = nullptr);
    static bool isValidBirthDate(const std::string& dob, std::string* normalizedOut = nullptr);
    static bool validateBirthDate(const std::string& dob, std::string* errorMsg = nullptr);
};

#endif
