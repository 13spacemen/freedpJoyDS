// A text file. Only a block of it is in memory: the label's text.
#pragma once
#include <stdio.h>
#include "label.h"

class TextView : public Label {
public:
  TextView(u8 x0, u8 x1, u8 y0, u8 y1);

  bool isOpen = false;
  int filePos = 0;           // where the text on the screen begins

  void open(const char *path, int start);
  void show();
  void hide();
  void redraw();
  void showFrom(int p) override;
  void scrollOn() override;
  void scrollBack() override;

private:
  static constexpr int BlockSize = 0x200;
  FILE *file = 0;
  int size = 0;

  void readBlock();
  void drawPosition();
  void clearPosition();
};
