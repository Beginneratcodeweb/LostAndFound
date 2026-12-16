#include "account.h"

#include <cctype>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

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

std::string AccountManager::escapeJson(const std::string& str) {
    std::string escaped;
    escaped.reserve(str.size());

    for (char c : str) {
        switch (c) {
            case '"':  escaped += "\\\""; break;
            case '\\': escaped += "\\\\"; break;
            case '\n': escaped += "\\n";  break;
            case '\r': escaped += "\\r";  break;
            case '\t': escaped += "\\t";  break;
            default:   escaped += c;      break;
        }
    }

    return escaped;
}

bool AccountManager::extractJsonString(const std::string& block, const std::string& key, std::string& out) {
    std::string searchKey = "\"" + key + "\"";
    size_t keyPos = block.find(searchKey);
    if (keyPos == std::string::npos) {
        return false;
    }

    size_t colonPos = block.find(':', keyPos + searchKey.size());
    if (colonPos == std::string::npos) {
        return false;
    }

    size_t quoteStart = block.find('"', colonPos + 1);
    if (quoteStart == std::string::npos) {
        return false;
    }

    std::string value;
    bool escaping = false;

    for (size_t i = quoteStart + 1; i < block.size(); ++i) {
        char c = block[i];
        if (escaping) {
            switch (c) {
                case '"':  value += '"';  break;
                case '\\': value += '\\'; break;
                case 'n':  value += '\n'; break;
                case 'r':  value += '\r'; break;
                case 't':  value += '\t'; break;
                default:   value += c;    break;
            }
            escaping = false;
        } else {
            if (c == '\\') {
                escaping = true;
            } else if (c == '"') {
                out = value;
                return true;
            } else {
                value += c;
            }
        }
    }

    return false;
}

bool AccountManager::extractJsonBool(const std::string& block, const std::string& key, bool& out) {
    std::string searchKey = "\"" + key + "\"";
    size_t keyPos = block.find(searchKey);
    if (keyPos == std::string::npos) {
        return false;
    }

    size_t colonPos = block.find(':', keyPos + searchKey.size());
    if (colonPos == std::string::npos) {
        return false;
    }

    size_t valStart = colonPos + 1;
    while (valStart < block.size() && std::isspace(static_cast<unsigned char>(block[valStart]))) {
        ++valStart;
    }

    if (block.compare(valStart, 4, "true") == 0) {
        out = true;
        return true;
    }
    if (block.compare(valStart, 5, "false") == 0) {
        out = false;
        return true;
    }

    return false;
}

AccountManager::AccountManager(const std::string& storageFile) : filePath(storageFile) {
    loadAccounts();
}

bool AccountManager::loadAccounts() {
    accounts.clear();

    std::ifstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();
    file.close();

    if (trim(content).empty()) {
        return true;
    }

    size_t pos = 0;
    while (pos < content.size()) {
        size_t objStart = content.find('{', pos);
        if (objStart == std::string::npos) {
            break;
        }

        int depth = 0;
        bool inString = false;
        bool escaping = false;
        size_t objEnd = std::string::npos;

        for (size_t i = objStart; i < content.size(); ++i) {
            char c = content[i];
            if (inString) {
                if (escaping) {
                    escaping = false;
                } else if (c == '\\') {
                    escaping = true;
                } else if (c == '"') {
                    inString = false;
                }
            } else {
                if (c == '"') {
                    inString = true;
                } else if (c == '{') {
                    ++depth;
                } else if (c == '}') {
                    --depth;
                    if (depth == 0) {
                        objEnd = i;
                        break;
                    }
                }
            }
        }

        if (objEnd == std::string::npos) {
            break;
        }

        std::string block = content.substr(objStart, objEnd - objStart + 1);
        UserAccount acc;
        bool hasUser = extractJsonString(block, "username", acc.username);
        bool hasPass = extractJsonString(block, "password", acc.password);
        extractJsonString(block, "fullName", acc.fullName);
        extractJsonString(block, "contact", acc.contact);
        extractJsonBool(block, "isVerified", acc.isVerified);

        if (hasUser && hasPass && !acc.username.empty()) {
            accounts.push_back(acc);
        }

        pos = objEnd + 1;
    }

    return true;
}

bool AccountManager::saveAccounts() const {
    fs::path pathObj(filePath);
    if (pathObj.has_parent_path() && !pathObj.parent_path().empty()) {
        std::error_code ec;
        fs::create_directories(pathObj.parent_path(), ec);
    }

    std::ofstream file(filePath, std::ios::trunc);
    if (!file.is_open()) {
        return false;
    }

    file << "[\n";
    for (size_t i = 0; i < accounts.size(); ++i) {
        const UserAccount& acc = accounts[i];
        file << "  {\n";
        file << "    \"username\": \"" << escapeJson(acc.username) << "\",\n";
        file << "    \"password\": \"" << escapeJson(acc.password) << "\",\n";
        file << "    \"fullName\": \"" << escapeJson(acc.fullName) << "\",\n";
        file << "    \"contact\": \"" << escapeJson(acc.contact) << "\",\n";
        file << "    \"isVerified\": " << (acc.isVerified ? "true" : "false") << "\n";
        file << "  }";
        if (i + 1 < accounts.size()) {
            file << ",";
        }
        file << "\n";
    }
    file << "]\n";

    file.close();
    return true;
}

int AccountManager::findAccountIndex(const std::string& username) const {
    for (size_t i = 0; i < accounts.size(); ++i) {
        if (accounts[i].username == username) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool AccountManager::isUsernameTaken(const std::string& username) const {
    return findAccountIndex(trim(username)) != -1;
}

AuthResult AccountManager::registerAccount(const std::string& username,
                                           const std::string& password,
                                           const std::string& fullName,
                                           const std::string& contact) {
    AuthResult result;

    std::string cleanUser = trim(username);
    std::string cleanName = trim(fullName);
    std::string cleanContact = trim(contact);

    if (cleanUser.empty() || password.empty() || cleanName.empty() || cleanContact.empty()) {
        result.success = false;
        result.message = "All fields (username, password, full name, contact) are required.";
        return result;
    }

    if (isUsernameTaken(cleanUser)) {
        result.success = false;
        result.message = "Username is already taken.";
        return result;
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
        result.success = false;
        result.message = "Failed to save account data to JSON file.";
        return result;
    }

    hasActiveSession = true;
    currentUser = newAccount;

    result.success = true;
    result.message = "Account registered successfully.";
    result.user = newAccount;
    return result;
}

AuthResult AccountManager::login(const std::string& username, const std::string& password) {
    AuthResult result;

    std::string cleanUser = trim(username);
    int idx = findAccountIndex(cleanUser);

    if (idx == -1 || accounts[idx].password != password) {
        result.success = false;
        result.message = "Invalid username or password.";
        return result;
    }

    hasActiveSession = true;
    currentUser = accounts[idx];

    result.success = true;
    result.message = "Login successful.";
    result.user = currentUser;
    return result;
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

bool AccountManager::setVerified(const std::string& username, bool verified) {
    int idx = findAccountIndex(trim(username));
    if (idx == -1) {
        return false;
    }

    accounts[idx].isVerified = verified;
    if (hasActiveSession && currentUser.username == accounts[idx].username) {
        currentUser.isVerified = verified;
    }

    return saveAccounts();
}

const std::vector<UserAccount>& AccountManager::getAllAccounts() const {
    return accounts;
}