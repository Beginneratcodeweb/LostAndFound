#include "account.h"
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

AccountManager::AccountManager(const std::string& accountFilePath)
    : filePath(accountFilePath) {
    loadAccounts();
}

std::string AccountManager::trim(const std::string& str) {
    size_t start = 0;
    while (start < str.size() && std::isspace(static_cast<unsigned char>(str[start]))) {
        ++start;
    }

    size_t end = str.size();
    while (end > start && std::isspace(static_cast<unsigned char>(str[end - 1]))) {
        --end;
    }

    return str.substr(start, end - start);
}

bool AccountManager::containsDelimiter(const std::string& str, char delimiter) {
    return str.find(delimiter) != std::string::npos ||
           str.find('\n') != std::string::npos ||
           str.find('\r') != std::string::npos;
}

bool AccountManager::loadAccounts() {
    accounts.clear();

    if (!fs::exists(filePath)) {
        return true; // File will be created when the first account is registered
    }

    std::ifstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string username, password, fullName, contact, verifiedStr;

        if (!std::getline(ss, username, ',')) continue;
        if (!std::getline(ss, password, ',')) continue;
        if (!std::getline(ss, fullName, ',')) continue;
        if (!std::getline(ss, contact, ',')) continue;
        std::getline(ss, verifiedStr, ',');

        UserAccount acc;
        acc.username = trim(username);
        acc.password = password;
        acc.fullName = trim(fullName);
        acc.contact = trim(contact);
        acc.isVerified = (trim(verifiedStr) == "1");

        if (!acc.username.empty()) {
            accounts.push_back(acc);
        }
    }

    return true;
}

bool AccountManager::saveAccounts() const {
    fs::path pathObj(filePath);
    if (pathObj.has_parent_path() && !pathObj.parent_path().empty()) {
        fs::create_directories(pathObj.parent_path());
    }

    std::ofstream file(filePath, std::ios::trunc);
    if (!file.is_open()) {
        return false;
    }

    for (const auto& acc : accounts) {
        file << acc.username << ","
             << acc.password << ","
             << acc.fullName << ","
             << acc.contact << ","
             << (acc.isVerified ? "1" : "0") << "\n";
    }

    return true;
}

bool AccountManager::isUsernameTaken(const std::string& username) const {
    std::string target = trim(username);
    for (const auto& acc : accounts) {
        if (acc.username == target) {
            return true;
        }
    }
    return false;
}

AuthResult AccountManager::registerAccount(
    const std::string& username,
    const std::string& password,
    const std::string& fullName,
    const std::string& contact
) {
    std::string cleanUser = trim(username);
    std::string cleanName = trim(fullName);
    std::string cleanContact = trim(contact);

    if (cleanUser.empty() || password.empty() || cleanName.empty() || cleanContact.empty()) {
        return {false, "All fields must be filled in.", {}};
    }

    if (containsDelimiter(cleanUser) || containsDelimiter(password) ||
        containsDelimiter(cleanName) || containsDelimiter(cleanContact)) {
        return {false, "Input cannot contain commas or new lines.", {}};
    }

    if (password.length() < 6) {
        return {false, "Password must be at least 6 characters long.", {}};
    }

    if (isUsernameTaken(cleanUser)) {
        return {false, "Username is already taken.", {}};
    }

    UserAccount newAccount;
    newAccount.username = cleanUser;
    newAccount.password = password;
    newAccount.fullName = cleanName;
    newAccount.contact = cleanContact;
    newAccount.isVerified = false;

    accounts.push_back(newAccount);

    if (!saveAccounts()) {
        accounts.pop_back();
        return {false, "Failed to save account data to file.", {}};
    }

    hasActiveSession = true;
    currentUser = newAccount;

    return {true, "Registration successful.", newAccount};
}

AuthResult AccountManager::login(const std::string& username, const std::string& password) {
    std::string cleanUser = trim(username);

    if (cleanUser.empty() || password.empty()) {
        return {false, "Username and password are required.", {}};
    }

    for (const auto& acc : accounts) {
        if (acc.username == cleanUser && acc.password == password) {
            hasActiveSession = true;
            currentUser = acc;
            return {true, "Login successful.", acc};
        }
    }

    return {false, "Invalid username or password.", {}};
}

void AccountManager::logout() {
    hasActiveSession = false;
    currentUser = UserAccount{};
}

bool AccountManager::isLoggedIn() const {
    return hasActiveSession;
}

UserAccount AccountManager::getCurrentUser() const {
    return currentUser;
}