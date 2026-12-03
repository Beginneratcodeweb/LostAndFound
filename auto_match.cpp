#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <cmath>
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

struct MatchResult {
    int lostId;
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

    vector<vector<int>> dp(
        m + 1, vector<int>(n + 1)
    );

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

vector<string> getWords(const json& values) {
    vector<string> words;

    for (const auto& value : values) {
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

double jaccardSimilarity(
    vector<string> a,
    vector<string> b
) {
    if (a.empty() && b.empty()) return 0;

    int intersection = 0;
    int unionCount = 0;

    for (const string& word : a) {
        if (find(b.begin(), b.end(), word) != b.end()) {
            intersection++;
        }
    }

    unionCount = a.size() + b.size() - intersection;

    if (unionCount == 0) return 0;

    return (double)intersection / unionCount * 100;
}

double calculateScore(
    const json& lost,
    const json& found,
    MatchResult& result
) {
    result.nameScore = levenshteinSimilarity(
        lost.value("nama", ""),
        found.value("nama", "")
    );

    result.locationScore = levenshteinSimilarity(
        lost.value("lokasi", ""),
        found.value("lokasi", "")
    );

    result.keywordScore = jaccardSimilarity(
        getWords(lost.value("kata_kunci", json::array())),
        getWords(found.value("kata_kunci", json::array()))
    );

    result.typeScore = jaccardSimilarity(
        getWords(lost.value("jenis", json::array())),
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
    ifstream lostFile("data/lost_items.json");
    ifstream foundFile("data/found_items.json");

    if (!lostFile.is_open() || !foundFile.is_open()) {
        cerr << "Gagal membuka file JSON!" << endl;
        return 1;
    }

    json lostItems;
    json foundItems;

    try {
        lostFile >> lostItems;
        foundFile >> foundItems;
    } catch (const exception& e) {
        cerr << "Kesalahan JSON: " << e.what() << endl;
        return 1;
    }

    vector<MatchResult> results;

    for (const auto& lost : lostItems) {
        for (const auto& found : foundItems) {
            MatchResult result{};

            result.lostId = lost.at("id").get<int>();
            result.foundId = found.at("id").get<int>();

            calculateScore(lost, found, result);

            if (result.score >= 65) {
                results.push_back(result);
            }
        }
    }

    sort(
        results.begin(),
        results.end(),
        [](const MatchResult& a, const MatchResult& b) {
            return a.score > b.score;
        }
    );

    json output = json::array();

    for (const auto& result : results) {
        output.push_back({
            {"lost_id", result.lostId},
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

    ofstream outputFile("data/match_results.json");

    if (!outputFile.is_open()) {
        cerr << "Gagal menyimpan hasil!" << endl;
        return 1;
    }

    outputFile << output.dump(4);
    outputFile.close();

    cout << "Auto-Match selesai!" << endl;
    cout << "Jumlah kandidat: " << results.size() << endl;
    cout << "Hasil disimpan di data/match_results.json" << endl;

    return 0;
}
