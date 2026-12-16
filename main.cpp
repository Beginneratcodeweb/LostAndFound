#include "account.h"
#include <iostream>
#include <limits>
#include <string>

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void showMenu(const AccountManager& accountManager) {
    std::cout << "\n=== ACCOUNT MODULE TEST ===\n";
    if (accountManager.isLoggedIn()) {
        UserAccount user = accountManager.getCurrentUser();
        std::cout << "Status : Logged in as @" << user.username
                  << " (" << user.fullName << ")\n";
        std::cout << "1. Register new account\n";
        std::cout << "2. Login with another account\n";
        std::cout << "3. View active account info\n";
        std::cout << "4. Logout\n";
        std::cout << "0. Exitt\n";
    } else {
        std::cout << "Status : Not logged in\n";
        std::cout << "1. Register\n";
        std::cout << "2. Login\n";
        std::cout << "0. Exit\n";
    }
    std::cout << "Choose menu: ";
}

int main() {
    AccountManager accountManager("data/accounts.json");
    int choice = -1;

    while (true) {
        showMenu(accountManager);

        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number.\n";
            clearInputBuffer();
            continue;
        }
        clearInputBuffer(); // Buang sisa newline sebelum std::getline

        if (choice == 0) {
            std::cout << "Exiting program...\n";
            break;
        } else if (choice == 1) {
            std::string username, password, fullName, contact;

            std::cout << "\n--- Register ---\n";
            std::cout << "Username  : ";
            std::getline(std::cin, username);
            std::cout << "Password  : ";
            std::getline(std::cin, password);
            std::cout << "Full Name : ";
            std::getline(std::cin, fullName);
            std::cout << "Contact   : ";
            std::getline(std::cin, contact);

            AuthResult res = accountManager.registerAccount(username, password, fullName, contact);
            std::cout << (res.success ? "[SUCCESS] " : "[FAILED]  ") << res.message << "\n";
        } else if (choice == 2) {
            std::string username, password;

            std::cout << "\n--- Login ---\n";
            std::cout << "Username : ";
            std::getline(std::cin, username);
            std::cout << "Password : ";
            std::getline(std::cin, password);

            AuthResult res = accountManager.login(username, password);
            std::cout << (res.success ? "[SUCCESS] " : "[FAILED]  ") << res.message << "\n";
        } else if (choice == 3 && accountManager.isLoggedIn()) {
            UserAccount user = accountManager.getCurrentUser();
            std::cout << "\n--- Active Account ---\n";
            std::cout << "Username  : " << user.username << "\n";
            std::cout << "Full Name : " << user.fullName << "\n";
            std::cout << "Contact   : " << user.contact << "\n";
            std::cout << "Verified  : " << (user.isVerified ? "Yes" : "No") << "\n";
        } else if (choice == 4 && accountManager.isLoggedIn()) {
            accountManager.logout();
            std::cout << "[INFO] Logged out successfully.\n";
        } else {
            std::cout << "Unknown menu option.\n";
        }
    }

    return 0;
}