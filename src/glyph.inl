// Draws one 8x16 character. This file is included twice: with OVER 0 for a character with its paper, with OVER 1 for
// one over what is there, which keeps what is already drawn in the text colour. GLYPH is the method's name.
inline void Console::GLYPH(int cx, u8 cy, short c, const u16 *font, u16 fg, u16 bg, bool under)
{
  int x0 = cw * cx + xOff, y0 = ch * cy + yOff;
  int x1 = x0 + cw, y1 = y0 + ch - 1;

  for (int i = 0; i < 8; i++) {
    u16 v = font[c];
    for (int b = 0; b < 8; b++) upper[i][b] = (v & (1 << b)) >> b;
    c++;
    v = font[c];
    for (int b = 0; b < 8; b++) lower[i][b] = (v & (1 << b)) >> b;
    c++;
  }
  int mid = y0 + (y1 - y0) / 2;
  for (int x = x0; x < x1; x++) {
    int k = 0;
    for (int y = y0; y <= y1; y++) {
      if (y == mid + 1) k = 0;
      if (y <= mid) { if (!upper[x - x0][k]) pixelColor = bg; else pixelColor = fg; }
      else { if (!lower[x - x0][k]) pixelColor = bg; else pixelColor = fg; }
      k++;
      if (OVER) {
        u16 p;
        if (canvas->px[y * 256 + x] == (u16)(fg | 0x8000) || pixelColor == fg) p = fg | 0x8000;
        else p = pixelColor | 0x8000;
        canvas->px[y * 256 + x] = p;
        if (y == y1 && under) {
          if (p == 0x8000 || (u16)(pixelColor | 0x8000) == 0x8000) canvas->px[y * 256 + x] = 0x8000;
          else canvas->px[y * 256 + x] = fg | 0x8000;
        }
      } else {
        if (y == y1 && under) canvas->px[y * 256 + x] = fg | 0x8000;
        else canvas->px[y * 256 + x] = pixelColor | 0x8000;
      }
      lastPixel = y * 256 + x;
    }
  }
}
#undef GLYPH
#undef OVER
