// The selected text of a label: a line under it.
#pragma once
#include <nds.h>

class Selection {
public:
  Selection(u8 left, u8 right, u8 top, u8 bottom);

  u8 left, right, top, bottom;   // the text it is in
  u8 yOff = 0;
  bool visible = false;
  bool blinks = true;

  void show() { visible = true; }
  void hide();
  void blink();                  // once a frame
  void clear();                  // takes the line away
  void erase();                  // the back screen too
  void select(u8 fromX, u8 toX, u8 fromY, u8 toY);

private:
  u8 x0, x1, y0, y1;             // from x0 in row y0 to x1 in row y1
  void underline(u16 c);
};
