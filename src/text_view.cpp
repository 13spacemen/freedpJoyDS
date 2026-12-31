#include "text_view.h"
#include <algorithm>
#include <string.h>
#include "input.h"

// The place in the text is shown in the corner of the top screen.
static const int CornerLeft = 0x14, CornerRight = 0x1f, CornerRow = 11;

TextView::TextView(u8 x0, u8 x1, u8 y0, u8 y1) : Label(x0, x1, y0, y1)
{
  addScrollBar();
  addSelection();
  scrollBar->fades = true;
}

void TextView::open(const char *path, int start)
{
  if (file) fclose(file);
  file = fopen(path, "rb");
  isOpen = file != 0;
  size = 0;
  if (file) {
    fseek(file, 0, SEEK_END);
    size = ftell(file);
  }
  else printf("file not found");

  textLen = size;
  filePos = std::clamp(start, 0, size);
  *buf = 0;
  textStart = 0;
  readBlock();
  scrollBar->total = size;
  scrollBar->moveTo(filePos);
}

// Reads the text at filePos; at the end of the file the old text stays.
void TextView::readBlock()
{
  int n = std::min(size - filePos, BlockSize);
  if (!file || n <= 0) return;
  fseek(file, filePos, SEEK_SET);
  fread(buf, 1, n, file);
  buf[n] = 0;
  textStart = 0;
}

void TextView::show()
{
  Label::show();
  redraw();
}

void TextView::hide()
{
  Label::hide();
  clearPosition();
}

void TextView::redraw()
{
  if (!visible) return;
  draw();
  drawPosition();
}

void TextView::clearPosition()
{
  canvas = topScreen;
  for (int x = CornerLeft; x <= CornerRight; x++) putChar(x, CornerRow, ' ', Black, White);
  canvas = screen;
}

// "123/4567" at the right edge
void TextView::drawPosition()
{
  char s[50];
  const uint width = CornerRight - CornerLeft;
  sprintf(s, "%d/%d", filePos, size);
  if (strlen(s) > width) sprintf(s, "%d/%dk", filePos, size / 1000);
  if (strlen(s) > width) sprintf(s, "%d/%0.1fM", filePos, size * 0.000001);

  clearPosition();
  canvas = topScreen;
  int x = CornerRight;
  for (int i = strlen(s) - 1; i >= 0 && x >= CornerLeft; i--, x--) putChar(x, CornerRow, s[i], Black, White);
  canvas = screen;
}

void TextView::showFrom(int p)
{
  filePos = p >= 0 && p <= size ? p : 0;
  readBlock();
  redraw();
  scrollBar->moveTo(filePos);
  selection->clear();
}

void TextView::scrollOn()
{
  filePos += shown;
  if (filePos > size) filePos = size;
  else {
    readBlock();
    if (visible) {
      scrollTo(true);
      drawPosition();
    }
  }
  scrollBar->wake();
  scrollBar->moveTo(filePos);
  selection->clear();
}

void TextView::scrollBack()
{
  if (filePos <= 0) return;

  // the page before begins somewhere in the block before
  int old = filePos;
  filePos = std::max(old - BlockSize, 0);
  readBlock();
  int before = findPageBefore(strlen(buf) - 1);
  filePos = old - BlockSize + before;
  filePos = filePos > 0 ? filePos + 1 : 0;
  readBlock();

  if (visible) {
    if (pageRow >= 0) scrollTo(false);
    else turnPageBack();
    drawPosition();
  }
  scrollBar->wake();
  scrollBar->moveTo(filePos);
  selection->clear();
}
