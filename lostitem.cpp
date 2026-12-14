
#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

struct LostItem {
    string id;
    string name;
    string description;
    string image;
    string clue;
    string owner_name;
};

void addLostItem() {

    LostItem item;

    ifstream inputFile("data/lostitem.json");

    json data = json::array();

    if (inputFile.is_open()) {
        try {
            inputFile >> data;
        }
        catch (...) {
            data = json::array();
        }

        inputFile.close();
    }

    item.id = "L" + to_string(data.size() + 1);

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n================================\n";
    cout << "       LAPORAN BARANG HILANG\n";
    cout << "================================\n";

    cout << "Nama pelapor       : ";
    getline(cin, item.name);

    cout << "Deskripsi barang   : ";
    getline(cin, item.description);

    cout << "Gambar barang      : ";
    getline(cin, item.image);

    cout << "Clue / petunjuk    : ";
    getline(cin, item.clue);

    cout << "Nama pemilik       : ";
    getline(cin, item.owner_name);

    json newItem = {
        {"id", item.id},
        {"name", item.name},
        {"description", item.description},
        {"image", item.image},
        {"clue", item.clue},
        {"owner_name", item.owner_name}
    };

    data.push_back(newItem);

    ofstream outputFile("data/lostitem.json");

    if (outputFile.is_open()) {

        outputFile << data.dump(4);

        outputFile.close();

        cout << "\nLaporan berhasil disimpan!\n";
        cout << "ID Laporan: " << item.id << endl;

    } else {

        cout << "\nGagal menyimpan laporan!\n";

    }
}
