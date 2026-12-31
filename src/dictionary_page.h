// The page of the dictionary (eDIC). The meaning is shown on the top screen.
#pragma once
#include "icon_bar.h"
#include "key_pad.h"
#include "word_list.h"

class MainScreen;

class DictionaryPage : public Widget {
public:
  DictionaryPage(u8 x0, u8 x1, u8 y0, u8 y1, MainScreen *owner);

  WordList *history;
  bool passesText = true;    // the "eTXT" icon takes the meaning along

  void show();
  void hide();
  void showWords(const char *words);   // a list to pick from
  void handlePen();

private:
  MainScreen *owner;
  IconBar *menu, *upperBar, *lowerBar;
  Label *input, *meaning;
  WordList *matches;         // the words that begin like the input
  KeyPad *keys;
  char lastWord[0x81] = {};
  bool startAnew = false;    // the next key begins a new word

  void lookUp(const char *word);
  void lookUpInput();
  void changeMode();
  void handleKeys();
};
