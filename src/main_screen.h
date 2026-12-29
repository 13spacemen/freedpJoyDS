// The top screen, the program and the dictionary of the DS.
#pragma once
#include "controls.h"

// The top screen: reads the settings, builds the other pages, and saves the settings at the end.
class MainScreen : public Widget {
public:
    MainScreen();
    ~MainScreen() { saveSettings(); }
    virtual void goHome();
    virtual void openPage(u8 p);
    PageIcons *icons = 0;
    IconBar *bar = 0;
    AskBox *ask = 0;
    u8 page = 0;               // 0 start, 1 and 11 network (the second after picking a file), 2 and 21 files
    u8 tapped = 0;             // what was tapped in this frame: in the bar, then in the icons
    ReaderPage *readerPage = 0;
    DictionaryPage *dictionaryPage = 0;
    JoypadPage *joypadPage = 0;
    Label *title = 0, *log = 0, *about = 0;
    inline void hideTop();
    inline void showDictionary();
    inline void fill(u8 p);    // the same
    inline void setPage(u8 p);
    inline void tick();
    inline void showTapped();
    inline void showPage(u8 p, const u16 *a, const u16 *b, const u16 *c);  // its work; the icons' images
    void showStartPage();
};

// the program: main has one
class App : public MainScreen {
public:
    App() {}
    virtual void goHome();
    virtual void openPage(u8 p);
};

// The DS has room for one dictionary, LEXiTRON English-Thai.
class DsDictionary : public Dictionary {
public:
    DsDictionary() {}
    virtual void openAll();
};
