#include "selection.h"
#include "input.h"
#include "widget.h"

static const u16 LineColor = 0x240;

Selection::Selection(u8 left, u8 right, u8 top, u8 bottom)
  : left(left), right(right), top(top), bottom(bottom), x0(left), x1(left), y0(top), y1(top)
{
}

void Selection::hide()
{
  visible = false;
  erase();
}

void Selection::blink()
{
  if (!visible || !blinks) return;
  if (frames == 60) underline(White);
  else if (frames == 120) underline(LineColor);
}

void Selection::clear()
{
  blinks = false;
  underline(White);
}

void Selection::erase()
{
  for (int y = top * 16 + yOff; y <= bottom * 16 + 15 + yOff; y++)
    for (int x = left * 8; x < right * 8 + 7; x++) {
      int i = y * 256 + x;
      backScreen[i] = 0;
      bottomScreen[i] = bottomScreen[i] | Opaque;
    }
}

// The two ends can come in any order.
void Selection::select(u8 fromX, u8 toX, u8 fromY, u8 toY)
{
  underline(White);
  if (fromX < left || fromX > right || toX < left || toX > right) return;
  if (fromY < top || fromY > bottom || toY < top || toY > bottom) return;
  bool backwards = fromY > toY || (fromY == toY && fromX > toX);
  x0 = backwards ? toX : fromX;
  x1 = backwards ? fromX : toX;
  y0 = backwards ? toY : fromY;
  y1 = backwards ? fromY : toY;
  underline(LineColor);
}

void Selection::underline(u16 c)
{
  for (int row = y0; row <= y1; row++) {
    int from = row == y0 ? x0 : left;
    int to = row == y1 ? x1 : right;
    int y = row * 16 + 15 + yOff;
    for (int x = from * 8; x < to * 8 + 7; x++) {
      backScreen[y * 256 + x] = c;
      bottomScreen[y * 256 + x] = c | Opaque;
    }
  }
}
