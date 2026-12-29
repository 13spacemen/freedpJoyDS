// The text scrolls by a screenful: up, or down as far as `textRow`.
// Included twice: SCROLL is the method's name, STANDIN 1 adds the stand-ins of scrollTextUp.
__attribute__((noclone)) inline void Widget::SCROLL(bool up)
{

  canvas = bottomScreen + 1;
  eraseBox();
  drawText();
  short y0 = ty0 * 16 + 1, x0 = tx0 * 8 + 1, y1 = ty1 * 16 + 14, x1 = tx1 * 8 + 6;
  u16 end = textRow * 16;
  int h = y1 - y0;
  u16 step = 1;
  if (h > 29) step = h / 30 + 1;
  u16 speed = h * (x1 - x0) / 0x3000 + 1;
  gesture = -1;
  int pos = y0;
  if (up) {
    while (pos <= y1 && anim) {
      short g = gesture;
      upBy(px, speed, y0 + y1 - pos, x0, y0, x1);
      copyRows(px, back, y0 + y1 - pos, x0, y0, x1, pos);
      pos += speed;
      if (g == 1) { speed <<= 2; gesture = -1; }
      if (pos % step == 0) swiWaitForVBlank();
    }
    // STAND-IN: never runs. GCC drops it, but only after it has placed the loads of px and back, and its ways out count: the last copy must run
    // 0.70 to 0.75 times as often as the method (slots), so 2 of about 7 ways return. The author's text for that is not known.
    while (pos <= y1 && anim) {
      if (!anim) return;
      if (pos > y1 || !anim) break;
      if (pos > y1) break;
      if (!anim) return;
    }
  } else {
    while (pos <= end && anim) {
      downBy(px, speed, pos, x0, x1, y1);
      short from = y0 + end - pos;
      copyRows(px, back, y0, x0, from, x1, end);
      pos += speed;
      if (gesture == 2) { speed <<= 2; gesture = -1; }
      if (pos % step == 0) swiWaitForVBlank();
    }
    if (pos <= end && ((bool *)this)[0x32]) swiWaitForVBlank();      // `anim`: read from memory once more
  }
#if STANDIN
  scrollNamesStandIn(x0);
  lastRowsStandIn(this, px, back, y0, x0, y0, x1, y1);
#else
  copyRows(px, back, y0, x0, y0, x1, y1);
#endif
  canvas = onTop ? &topScreen : bottomScreen;
  drawBox();
}
