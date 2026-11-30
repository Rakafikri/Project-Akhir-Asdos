#ifndef HIGHSCORE_H
#define HIGHSCORE_H

#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <cctype>

struct ScoreEntry {
    std::string name;
    int score;
    int maxTile;
    int moves;
    std::string date;
};

// Fungsi helper untuk membersihkan spasi di awal dan akhir
inline std::string trimString(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

// Dapatkan tanggal saat ini dalam format YYYY-MM-DD
inline std::string getSystemDate() {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    char buf[32];
    if (t) {
        snprintf(buf, sizeof(buf), "%04d-%02d-%02d", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
    } else {
        snprintf(buf, sizeof(buf), "2026-11-20");
    }
    return std::string(buf);
}

// Muat daftar high score dari file highscore.txt
inline std::vector<ScoreEntry> loadHighScores() {
    std::vector<ScoreEntry> entries;
    std::ifstream file("highscore.txt");
    if (!file.is_open()) return entries;

    std::string line;
    while (std::getline(file, line)) {
        std::string trimmed = trimString(line);
        if (trimmed.empty()) continue;

        // Cek jika format legacy (dua angka sederhana, misal "22496 0")
        if (line.find('|') == std::string::npos) {
            std::stringstream ss(line);
            int b = 0, l = 0;
            if (ss >> b >> l && b > 0) {
                ScoreEntry e;
                e.name = "Alkemis_Legenda";
                e.score = b;
                e.maxTile = 1024;
                e.moves = 500;
                e.date = getSystemDate();
                entries.push_back(e);
            }
            continue;
        }

        // Abaikan baris header, separator, dan judul
        if (line.find("NAMA") != std::string::npos ||
            line.find("---") != std::string::npos ||
            line.find("===") != std::string::npos ||
            line.find("PERINGKAT") != std::string::npos ||
            line.find("Catatan") != std::string::npos) {
            continue;
        }

        // Parsing baris tabel: RANK | NAMA | SKOR | UNSUR MAX | LANGKAH | TANGGAL
        std::vector<std::string> tokens;
        std::stringstream ss(line);
        std::string token;
        while (std::getline(ss, token, '|')) {
            tokens.push_back(trimString(token));
        }

        if (tokens.size() >= 4) {
            try {
                ScoreEntry e;
                e.name = tokens[1].empty() ? "Alkemis" : tokens[1];
                e.score = std::stoi(tokens[2]);
                e.maxTile = std::stoi(tokens[3]);
                e.moves = (tokens.size() > 4 && !tokens[4].empty()) ? std::stoi(tokens[4]) : 0;
                e.date = (tokens.size() > 5 && !tokens[5].empty()) ? tokens[5] : getSystemDate();
                entries.push_back(e);
            } catch (...) {
                // Abaikan kesalahan parsing pada baris rusak
            }
        }
    }
    file.close();

    // Urutkan menurun (skor tertinggi di atas)
    std::sort(entries.begin(), entries.end(), [](const ScoreEntry& a, const ScoreEntry& b) {
        if (a.score != b.score) return a.score > b.score;
        return a.maxTile > b.maxTile;
    });

    return entries;
}

// Simpan daftar high score ke highscore.txt dalam format tabel rapi
inline void saveHighScores(const std::vector<ScoreEntry>& entries) {
    std::ofstream file("highscore.txt");
    if (!file.is_open()) return;

    file << "==============================================================================\n";
    file << "                         PAPAN PERINGKAT REKOR 2048                           \n";
    file << "==============================================================================\n";
    file << " RANK |    NAMA PEMAIN     |   SKOR   | ANGKA MAX  | LANGKAH |   TANGGAL      \n";
    file << "------+------------------+----------+------------+---------+-----------------\n";

    for (size_t i = 0; i < entries.size() && i < 10; i++) {
        char rankBuf[8];
        snprintf(rankBuf, sizeof(rankBuf), "#%d", (int)(i + 1));

        char lineBuf[256];
        snprintf(lineBuf, sizeof(lineBuf),
            " %-4s | %-16s | %8d | %-10d | %-7d | %-15s\n",
            rankBuf,
            entries[i].name.substr(0, 16).c_str(),
            entries[i].score,
            entries[i].maxTile,
            entries[i].moves,
            entries[i].date.c_str()
        );
        file << lineBuf;
    }

    file << "==============================================================================\n";
    file << " Catatan: File ini menyimpan 10 rekor skor tertinggi permainan 2048.\n";
    file << "==============================================================================\n";
    file.close();
}

// Tambah rekor baru ke daftar high score
inline void addHighScoreEntry(const std::string& rawName, int score, int maxTile, int moves) {
    std::string name = trimString(rawName);
    if (name.empty()) name = "Alkemis";
    for (char& c : name) {
        if (c == '|' || c == '\n' || c == '\r') c = ' ';
    }
    name = trimString(name);
    if (name.length() > 16) name = name.substr(0, 16);

    std::vector<ScoreEntry> entries = loadHighScores();
    ScoreEntry newEntry;
    newEntry.name = name;
    newEntry.score = score;
    newEntry.maxTile = maxTile;
    newEntry.moves = moves;
    newEntry.date = getSystemDate();

    entries.push_back(newEntry);

    // Urutkan skor tertinggi di paling atas
    std::sort(entries.begin(), entries.end(), [](const ScoreEntry& a, const ScoreEntry& b) {
        if (a.score != b.score) return a.score > b.score;
        return a.maxTile > b.maxTile;
    });

    // Simpan Top 10 rekor terbaik
    if (entries.size() > 10) {
        entries.resize(10);
    }

    saveHighScores(entries);
}

// Dapatkan skor terbaik saat ini untuk ditampilkan di panel status
inline int getTopScore() {
    std::vector<ScoreEntry> entries = loadHighScores();
    if (!entries.empty()) {
        return entries[0].score;
    }
    return 0;
}

#endif
