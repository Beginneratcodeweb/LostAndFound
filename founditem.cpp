
#include "mainfounditem.h"
#include <fstream>
#include <limits>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

void addFoundItem() {
    FoundItem item;

    ifstream inputFile("data/founditem.json");
    json data = json::array();

    if (inputFile.is_open()) {
        try {
            inputFile >> data;
        } catch (...) {
            data = json::array();
        }

        inputFile.close();
    }

    item.id = "F" + to_string(data.size() + 1) + "L";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n================================\n";
    cout << "     LAPORAN BARANG DITEMUKAN\n";
    cout << "================================\n";

    cout << "Jenis barang           : ";
    getline(cin, item.category);

    cout << "Deskripsi barang       : ";
    getline(cin, item.description);

    cout << "Foto barang            : ";
    getline(cin, item.image);

    cout << "Lokasi penemuan        : ";
    getline(cin, item.found_location);

    cout << "Lokasi penitipan       : ";
    getline(cin, item.storage_location);

    cout << "Ciri khas barang       : ";
    getline(cin, item.unique_feature);

    json newItem = {
        {"id", item.id},
        {"category", item.category},
        {"description", item.description},
        {"image", item.image},
        {"found_location", item.found_location},
        {"storage_location", item.storage_location},
        {"unique_feature", item.unique_feature}
    };

    data.push_back(newItem);

    ofstream outputFile("data/founditem.json");

    if (outputFile.is_open()) {
        outputFile << data.dump(4);
        outputFile.close();

        cout << "\nLaporan berhasil disimpan!\n";
        cout << "ID Laporan: " << item.id << endl;
    } else {
        cout << "\nGagal menyimpan laporan!\n";
    }
}
