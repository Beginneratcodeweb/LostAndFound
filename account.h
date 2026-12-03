#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <vector>

struct UserAccount {
    std::string username;
    std::string password;
    std::string fullName;
    std::string contact;
    bool isVerified = false; // Optional: useful for Farel's verification module
};

struct AuthResult {
    bool success;
    std::string message;
    UserAccount activeUser;
};

class AccountManager {
private:
    std::string filePath;
    std::vector<UserAccount> accounts;
    bool hasActiveSession = false;
    UserAccount currentUser;

    static std::string trim(const std::string& str);
    static bool containsDelimiter(const std::string& str, char delimiter = ',');

public:
    explicit AccountManager(const std::string& accountFilePath);

    bool loadAccounts();
    bool saveAccounts() const;

    bool isUsernameTaken(const std::string& username) const;

    AuthResult registerAccount(
        const std::string& username,
        const std::string& password,
        const std::string& fullName,
        const std::string& contact
    );

    AuthResult login(const std::string& username, const std::string& password);
    void logout();

    bool isLoggedIn() const;
    UserAccount getCurrentUser() const;
};

#endif