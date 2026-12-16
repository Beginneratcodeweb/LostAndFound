#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <vector>

struct UserAccount {
    std::string username;
    std::string password;
    std::string fullName;
    std::string contact;
    bool isVerified = false;
};

struct AuthResult {
    bool success = false;
    std::string message;
    UserAccount user;
};

class AccountManager {
private:
    std::string filePath;
    std::vector<UserAccount> accounts;
    bool hasActiveSession = false;
    UserAccount currentUser;

    static std::string trim(const std::string& str);
    static std::string escapeJson(const std::string& str);
    static bool extractJsonString(const std::string& block, const std::string& key, std::string& out);
    static bool extractJsonBool(const std::string& block, const std::string& key, bool& out);

    bool loadAccounts();
    bool saveAccounts() const;
    int findAccountIndex(const std::string& username) const;

public:
    explicit AccountManager(const std::string& storageFile = "data/accounts.json");

    bool isUsernameTaken(const std::string& username) const;
    AuthResult registerAccount(const std::string& username,
                               const std::string& password,
                               const std::string& fullName,
                               const std::string& contact);

    AuthResult login(const std::string& username, const std::string& password);
    void logout();

    bool isLoggedIn() const;
    UserAccount getCurrentUser() const;
    bool setVerified(const std::string& username, bool verified);
    const std::vector<UserAccount>& getAllAccounts() const;
};

#endif