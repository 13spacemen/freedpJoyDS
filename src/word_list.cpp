#include "word_list.h"
#include <algorithm>
#include <string.h>
#include "input.h"

WordList::WordList(u8 x0, u8 x1, u8 y0, u8 y1) : Label(x0, x1, y0, y1)
{
  addScrollBar();
}

void WordList::refill()
{
  putText(words.join());
  colorLines();
}

void WordList::colorLines()
{
  clearStyles();
  bool blue = true;
  int start = 0;
  for (int i = 0; i < textLen; i++)
    if (buf[i] == '\n') {
      addStyle(start, i, blue ? 0x7ce0 : Black, White, false);
      blue = !blue;
      start = i + 1;
    }
  draw();
}

void WordList::scrollToLine(const char *name)
{
  const char *line = strstr(buf, name);
  textStart = line ? std::max(line - buf - 2, 0) : 0;    // the picture's two characters are before the name
}

// Copies the line under the pen; it can be longer than a row.
void WordList::pickLine()
{
  int from = textStart + rowStart(tileY - ty0);
  while (buf[from] && buf[from] < '\n') from++;          // the picture before a file's name
  if (buf[from] > '\n')
    while (from > 0 && buf[from - 1] > '\n') from--;
  int n = 0;
  while (buf[from + n] && buf[from + n] != '\n' && n < 0x80) {
    picked[n] = buf[from + n];
    n++;
  }
  picked[n] = 0;
}

void WordList::handlePen()
{
  scrollBar->handlePen();
  if (visible && penInside()) {
    if (gesture == Tap) pickLine();
    else if (gesture == SwipeUp) scrollOn();
    else if (gesture == SwipeDown) scrollBack();
  }
}
