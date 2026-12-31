// Text in a rectangle, with a scroll bar and a selection if they are added.
#pragma once
#include <sys/types.h>
#include <vector>
#include "scroll_bar.h"
#include "selection.h"
#include "widget.h"

// How the characters from..to of a text look.
struct Style {
  int from, to;
  bool underline;
  u16 fg, bg;
};

class Label : public Widget {
public:
  Label(u8 x0, u8 x1, u8 y0, u8 y1);

  ScrollBar *scrollBar = 0;
  Selection *selection = 0;
  char *buf;                 // the text

  // What the pen chose. A tap copies the word under the pen and the two after it when the pen goes up.
  char selected[0x201] = {}; // the text selected with a long press
  char word[0x21] = {}, word2[0x21] = {}, word3[0x21] = {};
  char rest[0x21] = {};      // the text from the pen on

  void addScrollBar();
  void addSelection();
  void setEditable();
  void setColors(u16 fg, u16 bg);

  void show();
  void hide();
  void setVisible(bool v) { if (v) show(); else hide(); }
  void draw();

  void putText(const char *s);        // replaces the text
  void print(const char *s);          // adds to it

  void clearStyles() { styles.clear(); }
  void addStyle(int from, int to, u16 fg, u16 bg, bool underline);

  // editing, at the caret
  void insertChar(u8 c);
  void backspace();
  void deleteChar();

  virtual void showFrom(int p);
  virtual void scrollOn();
  virtual void scrollBack();

  void handlePen();          // once a frame: taps, swipes and selecting

  // Reads the words on the screen aloud that the dictionary knows, until the screen is touched;
  // `title` shows them.
  void readAloud(Label *title);

protected:
  static const uint bufSize = 0x2800;
  int textStart = 0;         // the first character on the screen
  int textLen = 0;
  int shown = 0;             // how many characters are on the screen
  bool more = true;          // there is text after them

  void scrollTo(bool up);
  void turnPageBack();
  int findPageBefore(int start);
  int pageRow = 0;           // findPageBefore: the row where the old text begins, -1 if it is in the middle of a line
  int rowStart(int row);     // the first character of a row

private:
  std::vector<Style> styles;
  u16 plainFg = Black, plainBg = White;

  // drawing
  u8 cx = 0, cy = 0;         // the cell the next character goes to
  short lineLen[50] = {};    // characters in each row
  int marks = 0, backMarks = 0;  // Thai marks in the row so far; those that went to the end of the row before
  bool wentBack = false;     // the last mark did
  void drawText();
  void nextCell(u8 c);
  void stepBack();
  Style styleAt(int p);

  // the caret
  int caret = 0;             // its place in the text
  u8 caretX = 0, caretY = 0; // its column in the text and its row; 0xff: not on the screen
  bool editable = false;
  void caretMoved();

  int cellAt(int row, int column);
  int charAt(int row, int column);
  void pickWord();
  void copySelected();
};
