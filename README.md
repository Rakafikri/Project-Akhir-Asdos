# 2048 — The Alchemy 4x4 🔮

Game 2048 bertema alkimia yang jalan di terminal, dibuat pakai **C++ + ncurses**
untuk project akhir mata kuliah pemrograman.

Geser unsur logam di atas Tungku Transmutasi 4x4, lebur dua logam sejenis jadi
logam yang lebih murni, dan capai intisari termurni: **AURUM 2048**!

## Fitur

- Grid 4x4 dengan tile berwarna (warna beda tiap nilai, dari 2 sampai 2048+)
- Panel status: skor saat ini, rekor tertinggi, jumlah langkah, angka max, grid terisi
- Deteksi menang (tile 2048) — bisa lanjut main ke 4096+ lewat tombol `C`
- Deteksi kalah otomatis kalau papan penuh dan nggak ada yang bisa dilebur
- **Save & Resume**: sesi auto-save tiap langkah, lanjutkan lewat menu CONTINUE
- **High Score Top 10**: nama pemain, skor, angka max, langkah, tanggal —
  tersimpan rapi di `highscore.txt`, dengan highlight emas/perak/perunggu buat 3 besar
- **Story mode**: intro narasi alkimia 4 scene dengan efek typewriter, bisa di-skip
- Musik latar beda tiap layar (lobby / gameplay / story) + SFX ketikan (Windows)
- Layar judul + animasi loading pas game dibuka

## Kontrol

| Tombol        | Fungsi                                            |
|---------------|---------------------------------------------------|
| Panah / WASD  | Geser tile (di game) / navigasi (di menu)         |
| Enter         | Pilih menu / simpan nama rekor                    |
| R             | Reset papan, mulai sesi baru                      |
| Q             | Keluar ke menu (sesi otomatis tersimpan)          |
| C             | Lanjut main setelah mencapai 2048                 |
| S / ESC       | Skip story / lewati input nama                    |
| Backspace     | Hapus karakter saat mengetik nama                 |

## Cara Build (Windows)

Butuh:
- MinGW-w64 (`g++`) dengan support C++17
- ncurses untuk Windows (PDCurses), header tersedia sebagai `ncurses/curses.h`
- WinMM (bawaan Windows, buat audio)

Tinggal jalanin:

    build.bat

Atau manual:

    g++ main.cpp menu.cpp game.cpp story.cpp -o program.exe -std=c++17 -lncurses -lwinmm -DNCURSES_STATIC

Catatan:
- `-lwinmm` **wajib** ada buat `PlaySoundA` / `mciSendStringA` (audio), kalau nggak
  bakal gagal link.
- `-DNCURSES_STATIC` dipakai kalau ncurses-nya di-link statis.

## Cara Main

1. Build & jalankan `program.exe`
2. Tunggu layar judul + loading (bisa di-skip pakai `S`)
3. **PLAY** untuk sesi baru, **CONTINUE** untuk lanjut sesi sebelumnya
4. Capai tile **2048** buat menang; kalau papan penuh dan buntu, game over
5. Habis game over, masukkan nama buat dicatat di papan peringkat (**HIGH SCORE**)

Ukuran terminal: minimal **80x27**, paling nyaman **110x32** ke atas
(biar papan + panel skor + narasi story muat semua tanpa kepotong).

## Struktur Folder

    Project-Akhir-Dosen/
    ├── main.cpp          # Entry point & loop menu utama
    ├── menu.cpp          # Menu utama, leaderboard, inisialisasi warna
    ├── game.cpp          # Logika 2048, rendering, save/resume, dialog nama
    ├── story.cpp         # Layar judul, loading, intro narasi typewriter
    ├── head/
    │   ├── menu.h
    │   ├── game.h
    │   ├── story.h
    │   ├── audio.h       # BGM (PlaySound) + SFX ketikan (MCI) + resolver path audio
    │   └── highscore.h   # Baca/tulis papan peringkat highscore.txt
    ├── Sound/            # Aset audio: lobby, gameplay, story, typeclick (.wav)
    ├── build.bat         # Script build Windows
    └── .gitignore

File yang dibikin otomatis pas main (sengaja nggak ikut di-commit):

- `highscore.txt` — papan peringkat rekor
- `saved_game.txt` — sesi permainan buat fitur CONTINUE
- `program.exe` — hasil build
