#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <filesystem>
#include <sstream>
#include <limits>
#include "automatch.hpp"

using namespace std;
using json = nlohmann::json;
namespace fs = std::filesystem;

struct MatchResult {
    int foundId;
    double score;
    double nameScore;
    double locationScore;
    double keywordScore;
    double typeScore;
};

string normalize(string text) {
    string result;
    bool previousSpace = true;

    for (unsigned char c : text) {
        if (isalnum(c)) {
            result += tolower(c);
            previousSpace = false;
        } else if (isspace(c) && !previousSpace) {
            result += ' ';
            previousSpace = true;
        }
    }

    if (!result.empty() && result.back() == ' ') {
        result.pop_back();
    }

    return result;
}

double levenshteinSimilarity(string a, string b) {
    a = normalize(a);
    b = normalize(b);

    if (a.empty() && b.empty()) return 100;
    if (a.empty() || b.empty()) return 0;

    int m = a.size();
    int n = b.size();

    vector<vector<int>> dp(m + 1, vector<int>(n + 1));

    for (int i = 0; i <= m; i++) dp[i][0] = i;
    for (int j = 0; j <= n; j++) dp[0][j] = j;

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;

            dp[i][j] = min({
                dp[i - 1][j] + 1,
                dp[i][j - 1] + 1,
                dp[i - 1][j - 1] + cost
            });
        }
    }

    int maxLength = max(m, n);

    return (1.0 - (double)dp[m][n] / maxLength) * 100;
}

double wordSimilarity(string a, string b) {
    vector<string> wordsA;
    vector<string> wordsB;

    stringstream ssA(normalize(a));
    stringstream ssB(normalize(b));

    string word;

    while (ssA >> word) {
        wordsA.push_back(word);
    }

    while (ssB >> word) {
        wordsB.push_back(word);
    }

    if (wordsA.empty() || wordsB.empty()) return 0;

    int matched = 0;

    for (const string& wa : wordsA) {
        for (const string& wb : wordsB) {
            if (wa == wb) {
                matched++;
                break;
            }
        }
    }

    return (double)matched / max(wordsA.size(), wordsB.size()) * 100;
}

vector<string> getWords(const json& values) {
    vector<string> words;

    if (!values.is_array()) return words;

    for (const auto& value : values) {
        if (!value.is_string()) continue;

        string text = normalize(value.get<string>());
        string word = "";

        for (char c : text) {
            if (c == ' ') {
                if (!word.empty()) {
                    words.push_back(word);
                    word.clear();
                }
            } else {
                word += c;
            }
        }

        if (!word.empty()) {
            words.push_back(word);
        }
    }

    sort(words.begin(), words.end());
    words.erase(unique(words.begin(), words.end()), words.end());

    return words;
}

double jaccardSimilarity(vector<string> a, vector<string> b) {
    if (a.empty() && b.empty()) return 0;

    int intersection = 0;

    for (const string& word : a) {
        if (find(b.begin(), b.end(), word) != b.end()) {
            intersection++;
        }
    }

    int unionCount = a.size() + b.size() - intersection;

    if (unionCount == 0) return 0;

    return (double)intersection / unionCount * 100;
}

double calculateScore(
    const json& search,
    const json& found,
    MatchResult& result
) {
    result.nameScore = max(
        levenshteinSimilarity(
            search.value("nama", ""),
            found.value("nama", "")
        ),
        wordSimilarity(
            search.value("nama", ""),
            found.value("nama", "")
        )
    );

    result.locationScore = max(
        levenshteinSimilarity(
            search.value("lokasi", ""),
            found.value("lokasi", "")
        ),
        wordSimilarity(
            search.value("lokasi", ""),
            found.value("lokasi", "")
        )
    );

    result.keywordScore = jaccardSimilarity(
        getWords(search.value("kata_kunci", json::array())),
        getWords(found.value("kata_kunci", json::array()))
    );

    result.typeScore = jaccardSimilarity(
        getWords(search.value("jenis", json::array())),
        getWords(found.value("jenis", json::array()))
    );

    result.score =
        result.nameScore * 0.35 +
        result.locationScore * 0.25 +
        result.keywordScore * 0.25 +
        result.typeScore * 0.15;

    return result.score;
}

int main() {
    string basePath = "D:/Tugas Kuliah/S1/Pemdas/LostAndFound/data/";

    json search;

    cout << "====================================" << endl;
    cout << "       LOST AND FOUND SYSTEM" << endl;
    cout << "====================================" << endl;

    cout << "\nSedang mencari barang apa?" << endl;

    string nama, lokasi;
    vector<string> kataKunci;
    vector<string> jenis;

    cout << "\nNama Barang: ";
    getline(cin, nama);

    cout << "Lokasi Perkiraan Hilang: ";
    getline(cin, lokasi);

    string inputKeyword;
    cout << "Kata Kunci (pisahkan dengan koma): ";
    getline(cin, inputKeyword);

    string keyword;

    for (char c : inputKeyword) {
        if (c == ',') {
            if (!normalize(keyword).empty()) {
                kataKunci.push_back(keyword);
            }
            keyword.clear();
        } else {
            keyword += c;
        }
    }

    if (!normalize(keyword).empty()) {
        kataKunci.push_back(keyword);
    }

    int pilihanJenis;

    cout << "\nJenis Barang:" << endl;
    cout << "1. Barang" << endl;
    cout << "2. Uang" << endl;
    cout << "3. Alat" << endl;
    cout << "Pilih jenis: ";
    cin >> pilihanJenis;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (pilihanJenis == 1) {
        jenis.push_back("Barang");
    } else if (pilihanJenis == 2) {
        jenis.push_back("Uang");
    } else if (pilihanJenis == 3) {
        jenis.push_back("Alat");
    } else {
        cout << "Jenis tidak valid!" << endl;
        return 1;
    }

    if (normalize(nama).empty()) {
        cout << "Nama barang tidak boleh kosong!" << endl;
        return 1;
    }

    search = {
        {"nama", nama},
        {"lokasi", lokasi},
        {"kata_kunci", kataKunci},
        {"jenis", jenis}
    };

    ifstream foundFile(basePath + "found_items.json");

    if (!foundFile.is_open()) {
        cerr << "Gagal membuka file found_items.json!" << endl;
        return 1;
    }

    json foundItems;

    try {
        foundFile >> foundItems;
    } catch (const exception& e) {
        cerr << "Kesalahan JSON: " << e.what() << endl;
        return 1;
    }

    foundFile.close();

    if (!foundItems.is_array()) {
        cerr << "Format found_items.json tidak sesuai!" << endl;
        return 1;
    }

    cout << "\nMemulai Auto-Match..." << endl;

    vector<MatchResult> results;

    for (const auto& found : foundItems) {
        MatchResult result{};

        try {
            result.foundId = found.at("id").get<int>();
        } catch (const exception& e) {
            cerr << "ID barang tidak valid!" << endl;
            continue;
        }

        calculateScore(search, found, result);

        if (result.score >= 65) {
            results.push_back(result);
        }
    }

    sort(
        results.begin(),
        results.end(),
        [](const MatchResult& a, const MatchResult& b) {
            return a.score > b.score;
        }
    );

    int limit = min(5, (int)results.size());

    json output = json::array();

    for (int i = 0; i < limit; i++) {
        const auto& result = results[i];

        output.push_back({
            {"rank", i + 1},
            {"found_id", result.foundId},
            {"score", round(result.score * 100) / 100},
            {"details", {
                {"name", round(result.nameScore * 100) / 100},
                {"location", round(result.locationScore * 100) / 100},
                {"keywords", round(result.keywordScore * 100) / 100},
                {"type", round(result.typeScore * 100) / 100}
            }},
            {"status", result.score >= 80 ? "high_match" : "candidate"}
        });
    }

    ofstream outputFile(basePath + "match_result.json");

    if (!outputFile.is_open()) {
        cerr << "Gagal menyimpan hasil ke match_result.json!" << endl;
        return 1;
    }

    outputFile << output.dump(4);
    outputFile.close();

    cout << "\nAuto-Match selesai!" << endl;
    cout << "Top 5 Barang dengan Kecocokan Tertinggi" << endl;
    cout << "========================================" << endl;

    if (results.empty()) {
        cout << "Tidak ditemukan barang yang cocok." << endl;
    } else {
        for (int i = 0; i < limit; i++) {
            cout << "\nPeringkat " << i + 1 << endl;
            cout << "ID Barang    : " << results[i].foundId << endl;

            cout << "Skor Match   : "
                 << round(results[i].score * 100) / 100
                 << "%" << endl;

            cout << "Nama         : "
                 << round(results[i].nameScore * 100) / 100
                 << "%" << endl;

            cout << "Lokasi       : "
                 << round(results[i].locationScore * 100) / 100
                 << "%" << endl;

            cout << "Kata Kunci   : "
                 << round(results[i].keywordScore * 100) / 100
                 << "%" << endl;

            cout << "Jenis        : "
                 << round(results[i].typeScore * 100) / 100
                 << "%" << endl;

            cout << "Status       : "
                 << (results[i].score >= 80 ? "High Match" : "Candidate")
                 << endl;
        }
    }

    cout << "\nHasil disimpan di data/match_result.json" << endl;

    return 0;
}
