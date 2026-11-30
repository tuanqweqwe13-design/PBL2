#include "models/person/Account.h"
#include <algorithm>
#include <cctype>
#include <ctime>

Account::Account()
    : username(""), password(""), role(UserRole::USER), fullName(""),
      gender(""), birthDate(""), phone(""),
      priorityCategory(PassengerCategory::NORMAL),
      priorityStatus(PriorityStatus::NONE),
      frontImagePath(""), backImagePath(""), priorityExpiryDate("") {}

Account::Account(const std::string& username, const std::string& password, UserRole role,
                 const std::string& fullName, const std::string& gender,
                 const std::string& birthDate, const std::string& phone,
                 PassengerCategory priorityCategory, PriorityStatus priorityStatus,
                 const std::string& frontImagePath, const std::string& backImagePath,
                 const std::string& priorityExpiryDate)
    : username(username), password(password), role(role), fullName(fullName),
      gender(gender), birthDate(birthDate), phone(phone),
      priorityCategory(priorityCategory), priorityStatus(priorityStatus),
      frontImagePath(frontImagePath), backImagePath(backImagePath),
      priorityExpiryDate(priorityExpiryDate) {}

Account::~Account() {}

std::string Account::getUsername() const {
    return username;
}

void Account::setUsername(const std::string& u) {
    this->username = u;
}

std::string Account::getPassword() const {
    return password;
}

void Account::setPassword(const std::string& p) {
    this->password = p;
}

bool Account::checkPassword(const std::string& p) const {
    return this->password == p;
}

UserRole Account::getRole() const {
    return role;
}

void Account::setRole(UserRole r) {
    this->role = r;
}

std::string Account::getRoleString() const {
    switch (role) {
        case UserRole::ADMIN:
            return "ADMIN";
        case UserRole::STAFF:
            return "STAFF";
        case UserRole::USER:
        default:
            return "USER";
    }
}

std::string Account::getRoleVietnamese() const {
    switch (role) {
        case UserRole::ADMIN:
            return "Quản trị viên (Admin)";
        case UserRole::STAFF:
            return "Nhân viên bán vé";
        case UserRole::USER:
        default:
            return "Hành khách";
    }
}

UserRole Account::parseRole(const std::string& str) {
    std::string s = str;
    std::transform(s.begin(), s.end(), s.begin(), ::toupper);

    if (s == "ADMIN" || s == "QUAN TRI VIEN" || s == "QUẢN TRỊ VIÊN" || s == "QUANTRIVIEN" || s == "0") {
        return UserRole::ADMIN;
    }
    if (s == "STAFF" || s == "NHAN VIEN" || s == "NHÂN VIÊN" || s == "NHANVIEN" || s == "1") {
        return UserRole::STAFF;
    }
    return UserRole::USER;
}

std::string Account::getFullName() const {
    return fullName;
}

void Account::setFullName(const std::string& name) {
    this->fullName = name;
}

std::string Account::getGender() const {
    return gender;
}

void Account::setGender(const std::string& g) {
    this->gender = g;
}

std::string Account::getBirthDate() const {
    return birthDate;
}

void Account::setBirthDate(const std::string& dob) {
    this->birthDate = dob;
}

std::string Account::getPhone() const {
    return phone;
}

void Account::setPhone(const std::string& p) {
    this->phone = p;
}

PassengerCategory Account::getPriorityCategory() const {
    return priorityCategory;
}

void Account::setPriorityCategory(PassengerCategory cat) {
    this->priorityCategory = cat;
}

PriorityStatus Account::getPriorityStatus() const {
    return priorityStatus;
}

void Account::setPriorityStatus(PriorityStatus st) {
    this->priorityStatus = st;
}

std::string Account::getFrontImagePath() const {
    return frontImagePath;
}

void Account::setFrontImagePath(const std::string& path) {
    this->frontImagePath = path;
}

std::string Account::getBackImagePath() const {
    return backImagePath;
}

void Account::setBackImagePath(const std::string& path) {
    this->backImagePath = path;
}

std::string Account::getPriorityExpiryDate() const {
    return priorityExpiryDate;
}

void Account::setPriorityExpiryDate(const std::string& exp) {
    this->priorityExpiryDate = exp;
}

bool Account::isPriorityExpired() const {
    if (priorityExpiryDate.empty()) return false;
    if (priorityExpiryDate.length() != 10 || priorityExpiryDate[2] != '/' || priorityExpiryDate[5] != '/') {
        return false;
    }
    int d = 0, m = 0, y = 0;
    try {
        d = std::stoi(priorityExpiryDate.substr(0, 2));
        m = std::stoi(priorityExpiryDate.substr(3, 2));
        y = std::stoi(priorityExpiryDate.substr(6, 4));
    } catch (...) {
        return false;
    }
    std::time_t now = std::time(nullptr);
    std::tm* lt = std::localtime(&now);
    if (!lt) return false;
    int curY = lt->tm_year + 1900;
    int curM = lt->tm_mon + 1;
    int curD = lt->tm_mday;
    if (y != curY) return y < curY;
    if (m != curM) return m < curM;
    return d < curD;
}

bool Account::isPriorityApproved() const {
    return role == UserRole::USER &&
           priorityStatus == PriorityStatus::APPROVED &&
           priorityCategory != PassengerCategory::NORMAL &&
           !isPriorityExpired();
}

double Account::getDiscountRate() const {
    if (!isPriorityApproved()) {
        return 0.0;
    }
    // Tận dụng hàm tính giảm giá có sẵn trong lớp Passenger
    Passenger passenger("", fullName, phone, "", priorityCategory);
    return passenger.getDiscountRate();
}

std::string Account::getPriorityCategoryLabel() const {
    switch (priorityCategory) {
        case PassengerCategory::STUDENT:
            return "Học sinh / Sinh viên";
        case PassengerCategory::ELDERLY:
            return "Người cao tuổi";
        case PassengerCategory::NORMAL:
        default:
            return "Khách thường";
    }
}

std::string Account::getPriorityStatusLabel() const {
    switch (priorityStatus) {
        case PriorityStatus::PENDING:
            return "Chờ duyệt";
        case PriorityStatus::APPROVED:
            return isPriorityExpired() ? "Hết hạn" : "Đã duyệt";
        case PriorityStatus::REJECTED:
            return "Từ chối";
        case PriorityStatus::NONE:
        default:
            return "Chưa đăng ký";
    }
}

bool Account::validatePhone(const std::string& phone, std::string* errorMsg) {
    for (size_t i = 0; i < phone.length(); i++) {
        if (!std::isdigit(static_cast<unsigned char>(phone[i]))) {
            if (errorMsg) *errorMsg = "Số điện thoại chỉ được chứa các chữ số (0-9).";
            return false;
        }
    }
    if (phone.length() != 10) {
        if (errorMsg) {
            *errorMsg = "Số điện thoại phải có đúng 10 chữ số (hiện tại đã nhập " +
                        std::to_string(phone.length()) + "/10 số).";
        }
        return false;
    }
    if (phone[0] != '0') {
        if (errorMsg) *errorMsg = "Số điện thoại hợp lệ phải bắt đầu bằng chữ số 0 (VD: 0905123456).";
        return false;
    }
    char second = phone[1];
    if (second != '3' && second != '5' && second != '7' && second != '8' && second != '9') {
        if (errorMsg) {
            *errorMsg = "Đầu số điện thoại Việt Nam hợp lệ phải bắt đầu bằng 03, 05, 07, 08 hoặc 09 (VD: 0905123456).";
        }
        return false;
    }
    return true;
}

bool Account::isValidPhone(const std::string& phone) {
    return validatePhone(phone, nullptr);
}

bool Account::validateBirthDate(const std::string& dob, std::string* errorMsg) {
    // Bắt buộc đúng định dạng DD/MM/YYYY (10 ký tự: 2 số ngày / 2 số tháng / 4 số năm)
    if (dob.length() != 10 || dob[2] != '/' || dob[5] != '/') {
        if (errorMsg) {
            *errorMsg = "Ngày sinh phải đúng định dạng DD/MM/YYYY (đủ 2 số ngày, 2 số tháng, 4 số năm. VD: 05/04/2000).";
        }
        return false;
    }
    for (size_t i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!std::isdigit(static_cast<unsigned char>(dob[i]))) {
            if (errorMsg) {
                *errorMsg = "Ngày sinh phải đúng định dạng DD/MM/YYYY và chỉ chứa chữ số (VD: 05/04/2000).";
            }
            return false;
        }
    }

    int d = std::stoi(dob.substr(0, 2));
    int m = std::stoi(dob.substr(3, 2));
    int y = std::stoi(dob.substr(6, 4));

    if (m < 1 || m > 12) {
        if (errorMsg) *errorMsg = "Tháng sinh không hợp lệ (chỉ từ 01 đến 12).";
        return false;
    }
    if (y < 1900) {
        if (errorMsg) *errorMsg = "Năm sinh không hợp lệ (phải từ năm 1900 trở đi).";
        return false;
    }

    int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    bool isLeap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    if (isLeap) daysInMonth[1] = 29;

    if (d < 1 || d > daysInMonth[m - 1]) {
        if (errorMsg) {
            *errorMsg = "Ngày sinh không hợp lệ: tháng " + dob.substr(3, 2) +
                        "/" + dob.substr(6, 4) + " chỉ có từ 01 đến " +
                        std::to_string(daysInMonth[m - 1]) + " ngày.";
        }
        return false;
    }

    std::time_t now = std::time(nullptr);
    std::tm* localTm = std::localtime(&now);
    if (localTm) {
        int curY = localTm->tm_year + 1900;
        int curM = localTm->tm_mon + 1;
        int curD = localTm->tm_mday;
        if (y > curY || (y == curY && m > curM) || (y == curY && m == curM && d > curD)) {
            if (errorMsg) *errorMsg = "Ngày sinh không được lớn hơn ngày hiện tại.";
            return false;
        }
    }

    return true;
}

bool Account::isValidBirthDate(const std::string& dob, std::string* normalizedOut) {
    if (!validateBirthDate(dob, nullptr)) {
        return false;
    }
    if (normalizedOut) {
        *normalizedOut = dob;
    }
    return true;
}
