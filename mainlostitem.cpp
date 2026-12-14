#include "mainlostitem.h"
#include <iostream>

using namespace std;

int main() {
    int choice;

    cout << "============================" << endl;
    cout << "       LOST & FOUND         " << endl;
    cout << "============================" << endl;

    cout << "1. Laporan Barang Hilang" << endl;
    cout << "2. Keluar" << endl;

    cout << "Pilih menu: ";
    cin >> choice;

    switch (choice) {
        case 1:
            addLostItem();
            break;

        case 2:
            cout << "Program selesai." << endl;
            break;

        default:
            cout << "Pilihan tidak valid." << endl;
    }

    return 0;
}
