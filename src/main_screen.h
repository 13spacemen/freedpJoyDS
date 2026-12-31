// The start page; it owns the other pages and switches between them.
#pragma once
#include "dictionary_page.h"
#include "icon_bar.h"
#include "joypad_page.h"
#include "reader_page.h"

// The three pictures of the start page.
class PageIcons : public Widget {
public:
  enum Icon { None = -1, Reader, Dictionary, Joypad };

  PageIcons(u8 x0, u8 x1, u8 y0, u8 y1);
  void show();
  int tappedIcon();
};

class MainScreen : public Widget {
public:
  bool finished = false;     // the exit icon was tapped

  MainScreen();
  void tick();               // once a frame
  bool isPlayingRecord() { return joypadPage->isPlayingRecord(); }

  void showStartPage();
  void showReader();
  void readMeaning(const char *meaning, const char *word);   // in the reader
  void showDictionary();
  void showFoundWords();     // in the dictionary page

private:
  IconBar *bar;
  PageIcons *icons;
  Label *title, *about;
  Label *log;                // on the top screen
  ReaderPage *readerPage;
  DictionaryPage *dictionaryPage;
  JoypadPage *joypadPage;

  void hideStartPage();
  void clearHistory();
};
