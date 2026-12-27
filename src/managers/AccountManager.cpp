#include "managers/AccountManager.h"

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

LinkedList<Account>& AccountManager::getAccountList() {
    return accountList;
}

const LinkedList<Account>& AccountManager::getAccountList() const {
    return accountList;
}
