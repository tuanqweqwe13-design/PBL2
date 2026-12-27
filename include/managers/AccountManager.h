#ifndef ACCOUNT_MANAGER_H
#define ACCOUNT_MANAGER_H

#include "../models/person/Account.h"
#include "../core/LinkedList.h"

class AccountManager {
private:
    LinkedList<Account> accountList;

public:
    AccountManager();
    ~AccountManager();

    void addAccount(const Account& acc);
    Account* authenticate(const std::string& username, const std::string& password);
    Account* findAccount(const std::string& username);
    bool isPhoneUsed(const std::string& phone, const std::string& excludeUsername = "") const;
    bool registerAccount(const std::string& username, const std::string& password,
                         UserRole role = UserRole::USER, const std::string& fullName = "",
                         const std::string& gender = "", const std::string& birthDate = "",
                         const std::string& phone = "");
    bool removeAccount(const std::string& username);

    LinkedList<Account>& getAccountList();
    const LinkedList<Account>& getAccountList() const;
};

#endif
