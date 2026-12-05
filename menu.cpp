#include <ncurses/curses.h>
#include <fstream>
#include <string>
#include <vector>
#include <cstring>
#include "./head/menu.h"
#include "./head/game.h"
#include "./head/audio.h"
#include "./head/highscore.h"
using namespace std;

void MENU::initGame() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    start_color();
    init_pair(1, COLOR_CYAN, COLOR_BLACK);
    init_pair(2, COLOR_YELLOW, COLOR_BLACK);
    init_pair(3, COLOR_WHITE, COLOR_BLUE);
    init_pair(4, COLOR_WHITE, COLOR_BLACK);
    init_pair(5, COLOR_GREEN, COLOR_BLACK);
    init_pair(6, COLOR_RED, COLOR_BLACK);

    // Color pairs untuk tile 2048 (Kaya warna & kontras tinggi)
    init_pair(10, COLOR_WHITE, COLOR_BLACK);   // Kosong
    init_pair(11, COLOR_BLACK, COLOR_WHITE);   // 2: Putih
    init_pair(12, COLOR_BLACK, COLOR_CYAN);    // 4: Cyan
    init_pair(13, COLOR_WHITE, COLOR_BLUE);    // 8: Biru
    init_pair(14, COLOR_WHITE, COLOR_RED);     // 16: Merah
    init_pair(15, COLOR_WHITE, COLOR_MAGENTA); // 32: Magenta (Ungu)
    init_pair(16, COLOR_BLACK, COLOR_YELLOW);  // 64: Kuning Emas
    init_pair(17, COLOR_WHITE, COLOR_GREEN);   // 128: Hijau Emerald
    init_pair(18, COLOR_BLACK, COLOR_WHITE);   // 256: Putih Tebal
    init_pair(19, COLOR_YELLOW, COLOR_MAGENTA);// 512: Magenta teks Emas
    init_pair(20, COLOR_YELLOW, COLOR_BLUE);   // 1024: Biru teks Emas
    init_pair(21, COLOR_YELLOW, COLOR_RED);    // 2048: Merah Membara teks Emas (FUSION CORE)
    init_pair(22, COLOR_WHITE, COLOR_GREEN);   // >2048: Hijau Terang Kosmik
}

// Layar Bersih (Bintang di bagian kiri telah dihapus)
void MENU::tampilanBintang() {
    // Layar bersih tanpa bintang di bagian kiri sesuai permintaan
}

// Judul Game 2048 (Desain Estetik, Rapi, dan Berada Tepat di Tengah)
void MENU::tampilanJudul() {
    int max_x = getmaxx(stdscr);
    int cx = (max_x > 32) ? (max_x - 32) / 2 : 5;
    int awalX = 4;

    attron(COLOR_PAIR(1) | A_BOLD);
    mvprintw(awalX,     cx, "    ____    ___   _  _    ___  ");
    mvprintw(awalX + 1, cx, "   |___ \\  / _ \\ | || |  ( _ ) ");
    mvprintw(awalX + 2, cx, "     __) || | | || || |_ / _ \\ ");
    mvprintw(awalX + 3, cx, "    / __/ | |_| ||__   _| (_) |");
    mvprintw(awalX + 4, cx, "   |_____| \\___/    |_|  \\___/ ");
    attroff(COLOR_PAIR(1) | A_BOLD);

    attron(COLOR_PAIR(2) | A_BOLD);
    const char* sub = "~*~ THE ALCHEMY 4x4 ~*~";
    int sub_len = (int)strlen(sub);
    mvprintw(awalX + 6, (max_x > sub_len) ? (max_x - sub_len) / 2 : 5, "%s", sub);
    attroff(COLOR_PAIR(2) | A_BOLD);
}

// Menu Navigasi (5 Opsi) - Ditengahkan Secara Simetris
void MENU::tampilanMenu(int pilihan) {
    int max_x = getmaxx(stdscr);
    short int box_w = 34;
    short int kolom_kiriAtas = (max_x > box_w) ? (max_x - box_w) / 2 : 23;
    short int baris_kiriAtas = 12;
    short int kolom_kananBawah = kolom_kiriAtas + box_w;
    short int baris_kananBawah = baris_kiriAtas + 12;
    short int kolom, baris;

    // Bingkai Box Menu
    attron(COLOR_PAIR(1));
    mvaddch(baris_kiriAtas, kolom_kiriAtas, ACS_ULCORNER);
    for (kolom = kolom_kiriAtas + 1; kolom < kolom_kananBawah; kolom++) mvaddch(baris_kiriAtas, kolom, ACS_HLINE);
    mvaddch(baris_kiriAtas, kolom_kananBawah, ACS_URCORNER);

    for (baris = baris_kiriAtas + 1; baris < baris_kananBawah; baris++) {
        mvaddch(baris, kolom_kiriAtas, ACS_VLINE);
        mvaddch(baris, kolom_kananBawah, ACS_VLINE);
    }

    mvaddch(baris_kananBawah, kolom_kananBawah, ACS_LRCORNER);
    for (kolom = kolom_kananBawah - 1; kolom > kolom_kiriAtas; kolom--) mvaddch(baris_kananBawah, kolom, ACS_HLINE);
    mvaddch(baris_kananBawah, kolom_kiriAtas, ACS_LLCORNER);
    attroff(COLOR_PAIR(1));

    // Status sesi tersimpan
    bool ada_save = Game::hasSavedGame();
    string labelContinue = ada_save ? "CONTINUE (LANJUTKAN)" : "CONTINUE (TIDAK ADA)";

    const char* menuOpsi[5];
    menuOpsi[0] = "PLAY";
    menuOpsi[1] = labelContinue.c_str();
    menuOpsi[2] = "STORY";
    menuOpsi[3] = "HIGH SCORE";
    menuOpsi[4] = "QUIT";

    for (int i = 0; i < 5; i++) {
        int baris_teks = baris_kiriAtas + 1 + i * 2;
        int panjang_opsi = (int)string(menuOpsi[i]).length();
        int offset_x = (box_w - panjang_opsi) / 2;

        if (pilihan == i) {
            attron(COLOR_PAIR(3) | A_BOLD);
            mvprintw(baris_teks, kolom_kiriAtas + 1, "                                ");
            mvprintw(baris_teks, kolom_kiriAtas + offset_x - 2, "> %s <", menuOpsi[i]);
            attroff(COLOR_PAIR(3) | A_BOLD);
        } else {
            attron(COLOR_PAIR(4));
            mvprintw(baris_teks, kolom_kiriAtas + 1, "                                ");
            mvprintw(baris_teks, kolom_kiriAtas + offset_x, "%s", menuOpsi[i]);
            attroff(COLOR_PAIR(4));
        }
    }

    // Hint tombol navigasi
    attron(A_DIM);
    const char* hint = "Gunakan Panah / WASD  |  Enter: Pilih";
    int hint_x = (max_x > 36) ? (max_x - 36) / 2 : 22;
    mvprintw(baris_kananBawah + 1, hint_x, "%s", hint);
    attroff(A_DIM);
}

// High Score Header (Dikosongkan agar bagian atas judul menu bersih)
void MENU::tampilkanHighScore() {
    // Dikosongkan sesuai permintaan agar tidak ada teks rekor mengambang di atas judul
}

// Halaman Lengkap High Score (Papan Peringkat Rekor & Daftar Nama Pemain)
void MENU::tampilkanHighScoreLengkap() {
    clear();
    vector<ScoreEntry> entries = loadHighScores();

    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    int box_w = 76;
    int cx = (max_x > box_w) ? (max_x - box_w) / 2 : 2;
    int cy = (max_y > 22) ? (max_y - 22) / 2 : 1;

    // Header Leaderboard
    attron(COLOR_PAIR(1) | A_BOLD);
    mvprintw(cy,     cx, "+==========================================================================+");
    mvprintw(cy + 1, cx, "|                                LEADERBOARD                               |");
    mvprintw(cy + 2, cx, "|                  THE ALCHEMY GRID       TRANSMUTASI 2048                 |");
    mvprintw(cy + 3, cx, "+==========================================================================+");
    attroff(COLOR_PAIR(1) | A_BOLD);

    // Header Kolom Tabel
    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(cy + 4, cx, "| RANK |   NAMA PEMAIN    |   SKOR   | ANGKA MAX  | LANGKAH |   TANGGAL    |");
    attroff(COLOR_PAIR(2) | A_BOLD);

    attron(COLOR_PAIR(1));
    mvprintw(cy + 5, cx, "+------+------------------+----------+------------+---------+--------------+");
    attroff(COLOR_PAIR(1));

    int row_y = cy + 6;
    if (entries.empty()) {
        attron(COLOR_PAIR(4) | A_DIM);
        mvprintw(row_y,     cx, "|                                                                          |");
        mvprintw(row_y + 1, cx, "|          [ BELUM ADA REKOR TERCATAT, AYO JADI PEMAIN PERTAMA! ]          |");
        mvprintw(row_y + 2, cx, "|                                                                          |");
        attroff(COLOR_PAIR(4) | A_DIM);
        row_y += 3;
    } else {
        // Tampilkan hingga maksimal 10 entri
        int max_show = (max_y < 25) ? 7 : 10;
        for (size_t i = 0; i < entries.size() && (int)i < max_show; i++) {
            char rankStr[8];
            snprintf(rankStr, sizeof(rankStr), "#%d", (int)(i + 1));

            // Highlight khusus Top 3 (Emas, Perak, Perunggu)
            int color = 4;
            int attr = A_NORMAL;
            if (i == 0) {
                color = 2; // Kuning Emas
                attr = A_BOLD;
            } else if (i == 1) {
                color = 1; // Cyan Perak
                attr = A_BOLD;
            } else if (i == 2) {
                color = 5; // Hijau Perunggu
                attr = A_BOLD;
            }

            // Helper lambda untuk membuat teks/angka berada tepat di tengah (center alignment)
            auto centerText = [](const string& text, int width) {
                int len = (int)text.length();
                if (len >= width) return text.substr(0, width);
                int left = (width - len) / 2;
                int right = width - len - left;
                return string(left, ' ') + text + string(right, ' ');
            };

            attron(COLOR_PAIR(1));
            mvprintw(row_y, cx, "|");
            attroff(COLOR_PAIR(1));

            // Kolom RANK (Tengah)
            attron(COLOR_PAIR(color) | attr);
            mvprintw(row_y, cx + 1, "%s", centerText(rankStr, 6).c_str());
            attroff(COLOR_PAIR(color) | attr);

            attron(COLOR_PAIR(1));
            mvprintw(row_y, cx + 7, "|");
            attroff(COLOR_PAIR(1));

            // Kolom NAMA PEMAIN
            attron(COLOR_PAIR(color) | attr);
            mvprintw(row_y, cx + 8, " %-16s ", entries[i].name.substr(0, 16).c_str());
            attroff(COLOR_PAIR(color) | attr);

            attron(COLOR_PAIR(1));
            mvprintw(row_y, cx + 26, "|");
            attroff(COLOR_PAIR(1));

            // Kolom SKOR (Tengah)
            attron(COLOR_PAIR(color) | attr);
            mvprintw(row_y, cx + 27, "%s", centerText(to_string(entries[i].score), 10).c_str());
            attroff(COLOR_PAIR(color) | attr);

            attron(COLOR_PAIR(1));
            mvprintw(row_y, cx + 37, "|");
            attroff(COLOR_PAIR(1));

            // Kolom ANGKA MAX (Tengah)
            attron(COLOR_PAIR(color) | attr);
            mvprintw(row_y, cx + 38, "%s", centerText(to_string(entries[i].maxTile), 12).c_str());
            attroff(COLOR_PAIR(color) | attr);

            attron(COLOR_PAIR(1));
            mvprintw(row_y, cx + 50, "|");
            attroff(COLOR_PAIR(1));

            // Kolom LANGKAH (Tengah)
            attron(COLOR_PAIR(color) | attr);
            mvprintw(row_y, cx + 51, "%s", centerText(to_string(entries[i].moves), 9).c_str());
            attroff(COLOR_PAIR(color) | attr);

            attron(COLOR_PAIR(1));
            mvprintw(row_y, cx + 60, "|");
            attroff(COLOR_PAIR(1));

            // Kolom TANGGAL (Tengah)
            attron(COLOR_PAIR(color) | attr);
            mvprintw(row_y, cx + 61, "%s", centerText(entries[i].date.substr(0, 10), 14).c_str());
            attroff(COLOR_PAIR(color) | attr);

            attron(COLOR_PAIR(1));
            mvprintw(row_y, cx + 75, "|");
            attroff(COLOR_PAIR(1));

            row_y++;
        }
    }

    // Border bawah tabel
    attron(COLOR_PAIR(1));
    mvprintw(row_y, cx, "+------+------------------+----------+------------+---------+--------------+");
    row_y++;
    attroff(COLOR_PAIR(1));

    // Keterangan status dan navigasi kembali
    attron(COLOR_PAIR(4));
    mvprintw(row_y, cx, "| Total Rekor Tersimpan: %-3d Pemain                                        |", (int)entries.size());
    row_y++;
    attroff(COLOR_PAIR(4));

    attron(COLOR_PAIR(1) | A_BOLD);
    mvprintw(row_y, cx, "+==========================================================================+");
    row_y++;
    attroff(COLOR_PAIR(1) | A_BOLD);

    attron(A_DIM);
    mvprintw(row_y + 1, cx + 14, "Tekan sembarang tombol untuk kembali ke menu...");
    attroff(A_DIM);

    refresh();
    nodelay(stdscr, FALSE);
    getch();
    flushinp();
}

// Loop Utama Menu
int MENU::menu() {
    nodelay(stdscr, FALSE);
    // Putar musik lobby (Collectathon Theme)
    playAudio("Musik/lobby.wav");

    int pilihan = 0;
    int ch;

    while (true) {
        clear();
        tampilanBintang();
        tampilanJudul();
        tampilanMenu(pilihan);
        refresh();

        ch = getch();
        if (ch == KEY_UP || ch == 'w' || ch == 'W') {
            pilihan--;
            if (pilihan < 0) pilihan = 4;
        }
        else if (ch == KEY_DOWN || ch == 's' || ch == 'S') {
            pilihan++;
            if (pilihan > 4) pilihan = 0;
        }
        else if (ch == 10 || ch == 13 || ch == KEY_ENTER || ch == '\n' || ch == '\r') {
            stopAudio();
            flushinp();
            return pilihan;
        }
    }
}
