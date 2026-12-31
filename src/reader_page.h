// The page that shows a text (eTXT). A tap on a word shows its meaning on the top screen.
#pragma once
#include "file_browser.h"
#include "icon_bar.h"
#include "text_view.h"
#include "word_list.h"

class MainScreen;

class ReaderPage : public Widget {
public:
  ReaderPage(u8 x0, u8 x1, u8 y0, u8 y1, MainScreen *owner);

  FileBrowser *browser;
  WordList *phrases;         // the words looked up here
  bool showsPassedText = false;

  void show();
  void hide();
  void passText(const char *text, const char *name);    // a text from the dictionary page, to read it here
  void handlePen();

private:
  MainScreen *owner;
  IconBar *menu, *wordBar, *readBar;
  TextView *view;
  Label *passedTitle, *passedText;
  WordList *history;         // the words looked up on the dictionary page
  Label *title, *meaning, *fileName;    // on the top screen
  bool showsHistory = false;
  bool openLast = true;      // open the text that was open when the program ended

  char word1[0x21] = {}, word2[0x21] = {}, word3[0x21] = {};    // the word tapped last and the next two
  char selected[0x201] = {};
  char lastWord[0x81] = {};  // the one whose meaning is shown

  void openLastText();
  void openChosenText();
  void showBrowserOrText();
  void showLists();
  void handleMenu();
  void handleWordBar();
  void handleReadBar();
  void setTitle(const char *s);
  void lookUp(const char *word, bool longest = false);
  void lookUpWords(const char *second, const char *third = 0);
  void lookUpPicked(WordList *list);
  void lookUpSelection(Label *label);
  void rememberWord();
};
