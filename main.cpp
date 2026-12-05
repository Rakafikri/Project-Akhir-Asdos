#ifdef _WIN32
#include <windows.h>
#endif

#include <ncurses/curses.h>
#include "./head/story.h"
#include "./head/game.h"
#include "./head/menu.h"
#include "./head/audio.h"
using namespace std;

int main() {
    initscr();
    curs_set(0);
    noecho();

    MENU menu;
    menu.initGame();

    playAudio("Musik/lobby.wav");

    // Inisialisasi tampilan awal judul & animasi loading
    Story story;
    story.Title();
    story.Loading();
    clear();
    refresh();

    bool running = true;
    bool first_play = true;
    while (running) {
        int pilihan = menu.menu();

        switch (pilihan) {
            case 0: {
                clear();
                refresh();
                flushinp();
                if (first_play) {
                    nodelay(stdscr, TRUE);
                    story.reset_skipped();
                    story.Intro();
                    first_play = false;
                    clear();
                    refresh();
                    flushinp();
                }
                Game start_game;
                start_game.game(false); // Mulai sesi baru
                break;
            }
            case 1: { // Lanjutkan permainan
                clear();
                refresh();
                flushinp();
                Game start_game;
                start_game.game(true);  // true = Muat sesi tersimpan
                break;
            }
            case 2: { // Story
                clear();
                refresh();
                flushinp();
                nodelay(stdscr, TRUE);
                story.reset_skipped();
                story.Intro();
                clear();
                refresh();
                flushinp();
                break;
            }
            case 3: { // HIGH SCORE (Lihat Catatan Rekor)
                clear();
                refresh();
                flushinp();
                menu.tampilkanHighScoreLengkap();
                break;
            }
            case 4: { // QUIT (Keluar)
                running = false;
                break;
            }
        }
    }

    stopAudio();
    endwin();
    return 0;
}
