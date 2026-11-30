#include "managers/AccountManager.h"
#include <iostream>
#include <iomanip>

AccountManager::AccountManager() {}

AccountManager::~AccountManager() {
    accountList.clear();
}

void AccountManager::addAccount(const Account& acc) {
    accountList.add(acc);
}

Account* AccountManager::authenticate(const std::string& username, const std::string& password) {
    for (int i = 0; i < accountList.size(); i++) {
        if (accountList[i].getUsername() == username && accountList[i].checkPassword(password)) {
            return &(accountList[i]);
        }
    }
    return nullptr;
}

Account* AccountManager::findAccount(const std::string& username) {
    for (int i = 0; i < accountList.size(); i++) {
        if (accountList[i].getUsername() == username) {
            return &(accountList[i]);
        }
    }
    return nullptr;
}

bool AccountManager::isPhoneUsed(const std::string& phone, const std::string& excludeUsername) const {
    if (phone.empty()) return false;
    for (int i = 0; i < accountList.size(); i++) {
        if (!excludeUsername.empty() && accountList[i].getUsername() == excludeUsername) {
            continue;
        }
        if (accountList[i].getPhone() == phone) {
            return true;
        }
    }
    return false;
}

bool AccountManager::registerAccount(const std::string& username, const std::string& password,
                                     UserRole role, const std::string& fullName,
                                     const std::string& gender, const std::string& birthDate,
                                     const std::string& phone) {
    if (findAccount(username) != nullptr || isPhoneUsed(phone)) {
        return false;
    }
    accountList.add(Account(username, password, role, fullName, gender, birthDate, phone));
    return true;
}

bool AccountManager::removeAccount(const std::string& username) {
    for (int i = 0; i < accountList.size(); i++) {
        if (accountList[i].getUsername() == username) {
            return accountList.removeAt(i);
        }
    }
    return false;
}

void AccountManager::displayAllAccounts() const {
    std::cout << "\n=========================================== DANH SÁCH TÀI KHOẢN ===========================================\n";
    std::cout << std::left << std::setw(15) << "Tên đăng nhập"
              << std::setw(24) << "Họ và tên"
              << std::setw(11) << "Giới tính"
              << std::setw(13) << "Ngày sinh"
              << std::setw(14) << "SĐT"
              << std::setw(16) << "Chức danh" << "\n";
    std::cout << "-----------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < accountList.size(); i++) {
        std::string roleStr = "Khách hàng";
        if (accountList[i].getRole() == UserRole::ADMIN) roleStr = "Quản trị viên";
        else if (accountList[i].getRole() == UserRole::STAFF) roleStr = "Nhân viên";

        std::string g = accountList[i].getGender().empty() ? "-" : accountList[i].getGender();
        std::string dob = accountList[i].getBirthDate().empty() ? "-" : accountList[i].getBirthDate();
        std::string ph = accountList[i].getPhone().empty() ? "-" : accountList[i].getPhone();

        std::cout << std::left << std::setw(15) << accountList[i].getUsername()
                  << std::setw(24) << accountList[i].getFullName()
                  << std::setw(11) << g
                  << std::setw(13) << dob
                  << std::setw(14) << ph
                  << std::setw(16) << roleStr << "\n";
    }
    std::cout << "===========================================================================================================\n";
}

LinkedList<Account>& AccountManager::getAccountList() {
    return accountList;
}
