// A label with a list of words, to pick one.
#pragma once
#include "label.h"
#include "string_list.h"

class WordList : public Label {
public:
  WordList(u8 x0, u8 x1, u8 y0, u8 y1);

  StringList words;
  char picked[0x81] = {};    // the line that was tapped, "": none

  void refill();             // shows `words`
  void colorLines();         // draws the text with every other line in another colour
  void scrollToLine(const char *name);     // begins with a file's or a directory's line
  void handlePen();

private:
  void pickLine();
};
