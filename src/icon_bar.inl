inline IconBar::IconBar(u8 x0, u8 x1, u8 y0, u8 y1, u8 w, u8 h) : Widget(x0, x1, y0, y1)
{
  it = Frames::iterator();
  this->w = w;
  this->h = h;
  images = new Frames(1);
  column = 0xff;
  taken = 0xff;
  hover = 0xff;
  unusedIcon = 0xff;
  hasText = false;
  lineColor = 0x7fff;
}

// the same as add(), for a bar with one picture
NO_BODY inline void IconBar::setPicture(u16 *picture) { add(picture); }

// draws the row of icons with a line after each
inline void IconBar::drawIcons()
{
  if (visible) {
    eraseBox();
    int i = 0;
    for (it = images->begin() + 1; it < images->end(); it++) {
      int y0 = ty0 * 16;
      int y1 = y0 + h;
      int x0 = tx0 * 8 + w * i;
      int x1 = x0 + w;
      unsigned k = 0;
      for (int y = y0; y < y1; y++)
        for (int x = x0; x < x1; x++) { canvas->px[y * 256 + x] = (*it)[k]; k++; }
      vline(x1, ty0 * 16 + 2, ty1 * 16 + 13, 0x7fff);
      i++;
    }
    i = 0;
    for (it = images->begin(); it < images->end(); it++) {
      vline(tx0 * 8 + w * i + w, ty0 * 16 + 2, ty1 * 16 + 13, lineColor);
      i++;
    }
    drawBox();
  }
}

