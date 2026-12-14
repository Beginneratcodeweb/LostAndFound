#include <iostream>
#include <string>
#include <limits>
#include "account.h"

using namespace std;

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void showMainMenu(AccountManager& accountManager) {
    int choice;

    do {
        cout << "\n================================\n";
        cout << "          LOST & FOUND          \n";
        cout << "================================\n";
        cout << "Selamat datang, "a
             << accountManager.getCurrentUser().fullName << "!\n";
        cout << "--------------------------------\n";
        cout << "1. Laporan Barang Hilang\n";
        cout << "2. Laporan Barang Ditemukan\n";
        cout << "3. Auto-Match Barang\n";
        cout << "4. Logout\n";
        cout << "0. Keluar Program\n";
        cout << "--------------------------------\n";
        cout << "Pilih menu: ";

        if (!(cin >> choice)) {
            clearInputBuffer();
            cout << "Input harus berupa angka.\n";
            continue;
        }

        switch (choice) {
            case 1:
                cout << "\nModul laporan barang hilang belum diintegrasikan.\n";
                break;

            case 2:
                cout << "\nModul laporan barang ditemukan belum diintegrasikan.\n";
                break;

            case 3:
                cout << "\nModul Auto-Match belum diintegrasikan.\n";
                break;

            case 4:
                accountManager.logout();
                cout << "\nBerhasil logout.\n";
                return;

            case 0:
                cout << "\nProgram selesai.\n";
                exit(0);

            default:
                cout << "\nPilihan tidak valid.\n";
        }

    } while (true);
}

void registerMenu(AccountManager& accountManager) {
    string username, password, fullName, contact;

    clearInputBuffer();

    cout << "\n========== REGISTRASI ==========\n";

    cout << "Nama lengkap: ";
    getline(cin, fullName);

    cout << "Username: ";
    getline(cin, username);

    cout << "Password: ";
    getline(cin, password);

    cout << "Kontak: ";
    getline(cin, contact);

    AuthResult result = accountManager.registerAccount(
        username, password, fullName, contact
    );

    cout << "\n" << result.message << endl;

    if (result.success) {
        showMainMenu(accountManager);
    }
}

void loginMenu(AccountManager& accountManager) {
    string username, password;

    clearInputBuffer();

    cout << "\n============ LOGIN ============\n";

    cout << "Username: ";
    getline(cin, username);

    cout << "Password: ";
    getline(cin, password);

    AuthResult result = accountManager.login(username, password);

    cout << "\n" << result.message << endl;

    if (result.success) {
        showMainMenu(accountManager);
    }
}

int main() {
    AccountManager accountManager("data/accounts.csv");

    int choice;

    do {
        cout << "\n================================\n";
        cout << "          LOST & FOUND          \n";
        cout << "================================\n";
        cout << "1. Registrasi\n";
        cout << "2. Login\n";
        cout << "0. Keluar\n";
        cout << "--------------------------------\n";
        cout << "Pilih menu: ";

        if (!(cin >> choice)) {
            clearInputBuffer();
            cout << "\nInput harus berupa angka.\n";
            continue;
        }

        switch (choice) {
            case 1:
                registerMenu(accountManager);
                break;

            case 2:
                loginMenu(accountManager);
                break;

            case 0:
                cout << "\nProgram selesai.\n";
                break;

            default:
                cout << "\nPilihan tidak valid.\n";
        }

    } while (choice != 0);

    return 0;
}
