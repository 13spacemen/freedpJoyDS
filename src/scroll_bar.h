// The scroll bar of a label.
#pragma once
#include "widget.h"

class Label;

class ScrollBar : public Widget {
public:
  ScrollBar(Label *target, u8 x, u8 y0, u8 y1);

  int total = 0;             // the length of the text
  bool fades = false;        // disappears when it isn't used

  void draw();
  void handlePen();          // once a frame
  void moveTo(int p);        // shows a position in the text
  void wake();               // brings it back

private:
  Label *target;
  int pos = 0;
  int idle = 0;              // for how long it wasn't used, in steps of 120 frames
  bool faded = false;

  // the way of the thumb, in pixels
  int trackTop() { return (ty0 + 1) * 16 + 3; }
  int trackBottom() { return ty1 * 16 - 5; }
};
