#include "widget.h"
#include "gfx.h"
#include "input.h"
#include "text.h"

vu16 *const bottomScreen = BG_BMP_RAM(0);
vu16 *const backScreen = BG_BMP_RAM(6);
vu16 *const topScreen = BG_BMP_RAM_SUB(0);

Widget::Widget(u8 x0, u8 x1, u8 y0, u8 y1)
  : bx0(x0), by0(y0), bx1(x1), by1(y1), tx0(x0), ty0(y0), tx1(x1), ty1(y1), screen(bottomScreen), canvas(bottomScreen)
{
}

void Widget::useTopScreen()
{
  screen = canvas = topScreen;
}

void Widget::hide()
{
  visible = false;
  eraseBox();
}

void Widget::eraseBox()
{
  fillRect(bx0 * 8, bx1 * 8 + 7, by0 * 16, by1 * 16 + 15, color);
}

void Widget::drawBox()
{
  hline(by0 * 16, bx0 * 8 + 1, bx1 * 8 + 6, frameColor);
  hline(by1 * 16 + 15, bx0 * 8 + 1, bx1 * 8 + 6, frameColor);
  vline(bx0 * 8, by0 * 16 + 1, by1 * 16 + 14, frameColor);
  vline(bx1 * 8 + 7, by0 * 16 + 1, by1 * 16 + 14, frameColor);
}

bool Widget::locatePen()
{
  int x = penX, y = penY;
  if (fromOrigin) {
    x -= xOff;
    y -= yOff;
  }
  if (gesture == Tap || gesture == LongPress) {
    pressX = x / 8;
    pressY = y / 16;
  }
  if (gesture == Tap || gesture == LongPress || gesture == Hold) {
    dragX = x / 8;
    dragY = y / 16;
  }
  tileX = tileY = -1;
  if (x == 0 || y == 0) return false;
  tileX = x / 8;
  tileY = y / 16;
  return true;
}

bool Widget::penInside()
{
  return locatePen() && tileX >= tx0 && tileX <= tx1 && tileY >= ty0 && tileY <= ty1;
}

void Widget::fillRect(int x0, int x1, int y0, int y1, u16 c)
{
  for (int y = y0; y <= y1; y++)
    for (int x = x0; x <= x1; x++) canvas[y * 256 + x] = c | Opaque;
}

void Widget::drawImage(const u16 *image, int x, int y, int w, int h)
{
  for (int j = y; j < y + h; j++)
    for (int i = x; i < x + w; i++) canvas[j * 256 + i] = *image++;
}

void Widget::glyph(int cx, int cy, int n, const u8 *font, u16 fg, u16 bg, bool underline, bool over)
{
  const u8 *rows = font + n * 16;
  int x0 = cx * 8 + xOff, y0 = cy * 16 + yOff;
  fg |= Opaque;
  bg |= Opaque;
  for (int y = 0; y < 16; y++)
    for (int x = 0; x < 8; x++) {
      vu16 &pixel = canvas[(y0 + y) * 256 + x0 + x];
      u16 c = rows[y] >> x & 1 ? fg : bg;
      if (over && pixel == fg) c = fg;
      if (underline && y == 15 && !(over && c == (Black | Opaque))) c = fg;
      pixel = c;
    }
}

void Widget::putChar(int cx, int cy, u8 c, u16 fg, u16 bg, bool underline, bool over)
{
  if (isThai(c)) glyph(cx, cy, c - 0xa1, thaiTiles, fg, bg, underline, over);
  else glyph(cx, cy, isLatin(c) ? c - ' ' : 0, latinTiles, fg, bg, underline, over);
}
