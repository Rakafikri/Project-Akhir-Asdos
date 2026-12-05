#pragma once

class MENU {
public:
    void initGame();
    void tampilanBintang();
    void tampilanJudul();
    void tampilanMenu(int pilihan);
    int  menu();
    void tampilkanHighScore();
    void tampilkanHighScoreLengkap();
};

typedef MENU Menu;
