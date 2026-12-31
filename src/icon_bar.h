// A row of pictures to tap.
#pragma once
#include <vector>
#include "widget.h"

class IconBar : public Widget {
public:
  static const int None = 0xff;

  IconBar(u8 x0, u8 x1, u8 y0, u8 y1, int height = 32);

  u16 lineColor = White;     // of the lines between the icons
  int hover = None;          // the icon under the pen

  void add(const u16 *picture) { pictures.push_back(picture); }
  void show();
  void setVisible(bool v) { if (v) show(); else hide(); }
  void draw();
  int tappedIcon();          // looks for the pen; returns the icon that was tapped in this frame, or None

private:
  static const int Width = 32;
  int height;
  std::vector<const u16 *> pictures;
};
