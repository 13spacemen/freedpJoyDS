// The keyboard on the screen, with a Latin and a Thai page.
#pragma once
#include "label.h"

struct Key {
  u8 c, shifted;
  u8 x;                      // its left edge in characters
  bool special;              // `c` is one of KeyPad::Command
};

class KeyPad : public Widget {
public:
  enum Command { None = -1, Backspace, Enter = 2, Shift, Space, SwitchPage, Delete, Clear };

  KeyPad(u8 x0, u8 x1, u8 y0, u8 y1, Label *field);

  void show();
  void draw();
  void handlePen();
  int takeKey();             // the character or command typed last, None if there is no new one
  void startField();         // empties the field but for the character typed last
  bool isThai() { return thai; }

private:
  static const int Rows = 5;

  Label *field;              // the text that is edited
  int typed = None, last = None;
  bool shift = false;
  bool thai = false;

  const Key *rowKeys(int row, int *count);
  void drawRow(int row);
  void press();
};
