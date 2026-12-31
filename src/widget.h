// The base of everything on the screen: a rectangle with a frame.
// Positions are in characters of 8x16 pixels, corners included.
#pragma once
#include <nds.h>
#include <sys/types.h>

// Bitmaps with 256 pixels a row. The hardware ignores single bytes written to them, hence volatile:
// the compiler must not turn a loop into memcpy or memset.
extern vu16 *const bottomScreen;
extern vu16 *const backScreen;     // what scrolls in on the bottom or the top screen is drawn here first
extern vu16 *const topScreen;

const u16 White = 0x7fff, Black = 0;
const u16 FieldColor = 0x77bd;     // behind titles, input fields and keys
const u16 Opaque = 0x8000;         // the bit that makes a pixel visible

class Widget {
public:
  Widget(u8 x0, u8 x1, u8 y0, u8 y1);

  u8 bx0, by0, bx1, by1;     // the box
  u8 tx0, ty0, tx1, ty1;     // the text in it
  u8 xOff = 0, yOff = 0;     // moves the characters by some pixels
  bool fromOrigin = false;   // the pen is measured with xOff and yOff too
  bool visible = false;
  u16 color = White;
  u16 frameColor = 0x14a5;
  vu16 *screen;              // where the widget is shown
  vu16 *canvas;              // where it is drawn: `screen`, or the back screen before it scrolls in

  // where a long press began, and where the pen is now
  int pressX = -1, pressY = -1, dragX = -1, dragY = -1;

  void useTopScreen();
  void hide();
  void eraseBox();
  void drawBox();            // the frame

protected:
  bool locatePen();          // finds out where the pen is; false: at the edge of the screen
  bool penInside();          // the same; true if the pen is on the text

  void fillRect(int x0, int x1, int y0, int y1, u16 c);
  void hline(int y, int x0, int x1, u16 c) { fillRect(x0, x1, y, y, c); }
  void vline(int x, int y0, int y1, u16 c) { fillRect(x, x, y0, y1, c); }
  void drawImage(const u16 *image, int x, int y, int w, int h);

  // Draws character `n` of a font, 16 bytes each. With `over` the pixels that already have the text's
  // colour stay: Thai vowels and tone marks are drawn over the letter before them.
  void glyph(int cx, int cy, int n, const u8 *font, u16 fg, u16 bg, bool underline = false, bool over = false);
  void putChar(int cx, int cy, u8 c, u16 fg, u16 bg, bool underline = false, bool over = false);
};
