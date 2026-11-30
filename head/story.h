#ifndef STORY_H
#define STORY_H

#ifdef _WIN32
#include <windows.h>
#else
#ifndef DWORD
typedef unsigned long DWORD;
#endif
#ifndef SND_ASYNC
#define SND_ASYNC 1
#endif
#ifndef SND_LOOP
#define SND_LOOP 2
#endif
#ifndef SND_PURGE
#define SND_PURGE 4
#endif
#ifndef SND_FILENAME
#define SND_FILENAME 0x00020000
#endif
#ifndef SND_NOSTOP
#define SND_NOSTOP 0x0010
#endif
#ifndef PLAYSOUND_DEFINED
#define PLAYSOUND_DEFINED
static inline void PlaySoundA(const char*, void*, unsigned long) {}
#endif
#endif

#include <ncurses/curses.h>
#include <string>

class Story {
public:
    void reciter(std::string text, int delay = 22);
    bool input();
    void wait_or_skip(int ms);
    void drawSkipHint();
    void playTypeClick();
    void Title();
    void Loading();
    void Intro();
    bool skipped() const { return _skipped; }
    void reset_skipped() { _skipped = false; }

private:
    bool _skipped = false;
};

#endif