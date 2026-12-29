

// timer interrupt while a sound plays: the buffer is done
void speechTimer(void)
{
  soundPlayed = true;
  if (soundFlag0) soundFlag1 = true;
  if (!soundFlag1) return;
  timerStop(0);
  soundDisable();
  return;
}

// a vertical line in the bitmap
static __attribute__((noinline)) void drawColumn(Widget *w, int x, int y0, int y1, int color)
{
  for (int y = y0; y <= y1; y++) {
    unsigned i = y * 256 + x;
    if (w->trans) w->canvas->px[i] |= color | 0xFFFF8000;
    else w->canvas->px[i] = color | 0xFFFF8000;
  }
}

// a horizontal line in the bitmap (STAND-IN)
static __attribute__((noinline)) void drawRow(Widget *w, int y, int x0, int x1, int color)
{
  for (int x = x0; x <= x1; x++) {
    int i = y * 256 + x;
    if (w->trans) w->canvas->px[i] |= color | 0xFFFF8000;
    else w->canvas->px[i] = color | 0xFFFF8000;
    if (x > x1) { int q = x; q = q * 3 + color; q = q * 3 + color; q = q * 3 + color; q = q * 3 + color; q = q * 3 + color; q = q * 3 + color; q = q * 3 + color; q = q * 3 + color; *(volatile int *)0x4000208 = q; }  // STAND-IN, never true here
  }
}

// gives a label a text selection
void Label::addSelection()
{
  hasSelection = true;
  selection = new Selection(tx0, tx1, ty0, ty1);
}

// adds to the start-up log, 0x200 bytes at most
void appendLog(char *log, const char *s) { appendText(log, 0x200, s); }
void appendLog_ool(char *log, const char *s) { appendLog(log, s); }

// marks the pixels of a rectangle, or takes the mark away
void Selection::markRows(int x0, int x1, int y0, int y1, char on)
{
  int right = x1;   // read before x0: the copied test of the loop compares it first
  y0 += yOff;
  y1 += yOff;
  for (int x = x0; x < right; x++)
    for (int y = y0; y <= y1; y++) {
      int i = y * 256 + x;
      canvas->px[i] = 0x7FFF;
      if (on) bottomScreen->px[i] = 0xffff;
      else bottomScreen->px[i] = 0xffff;
      *(int *)&last = i;
    }
}

// draws one 8x16 character over what is there (STAND-IN)
void drawCharOver(Console &console, int cx, u8 cy, short c, const u16 *font, u16 fg, u16 bg, bool under)
{
  u16 paper = bg;   // STAND-IN: numbers bg before fg (cmp bg, fg)
  console.glyphOver(cx, cy, c, font, fg, paper, under);
}

// draws one 8x16 character with its background
void drawChar(Console &console, int cx, u8 cy, short c, const u16 *font, u16 fg, u16 bg, bool under)
{
  console.glyph(cx, cy, c, font, fg, bg, under);
}

// The mark under the selected text goes, or comes back: one row, two rows, or row by row.
inline void Selection::unmarkEachRow(char on)
{
  for (u8 r = y0; r <= y1; r++) {
    if (r == y0) markRows(x0 * 8, right * 8 + 7, r * 16 + 15, r * 16 + 15, on);
    else if (r == y1) markRows(left * 8, x1 * 8 + 7, r * 16 + 15, r * 16 + 15, on);
    else markRows(left * 8, right * 8 + 7, r * 16 + 15, r * 16 + 15, on);
  }
}

void Selection::unmark(char on)
{
  if (y0 == y1)
    markRows_ool(x0 * 8, x1 * 8 + 7, y0 * 16 + 15, y0 * 16 + 15, on);
  else if (y1 - y0 == 1) {
    markRows_ool(x0 * 8, right * 8 + 7, y0 * 16 + 15, y0 * 16 + 15, on);
    markRows_ool(left * 8, x1 * 8 + 7, y1 * 16 + 15, y1 * 16 + 15, on);
  }
  else if (y1 - y0 > 1)
    unmarkEachRow(on);
}
// The bottom pixel line of the cells cx0..cx1 of the rows cy0..cy1, on the canvas and on the screen.
inline void Selection::underline(int cx0, int cx1, int cy0, int cy1, u16 c)
{
  int xs = cx0 * 8, xe = cx1 * 8 + 7, ys = cy0 * 16 + 15 + yOff, ye = cy1 * 16 + 15 + yOff;

  for (int x = xs; x < xe; x++)
    for (int y = ys; y <= ye; y++) {
      unsigned i = y * 256 + x;
      canvas->px[i] = c;
      ((Screen *)bottomScreen)->px[i] = c | 0x8000;
      last = i;
    }
}
// Marks the text between two cells: `a` = keep
// what the canvas shows, `b` = replace what the screen shows.
inline void Selection::rect(int cx0, int cx1, int cy0, int cy1, u16 c, bool a, bool b)
{
  cy0 += yOff;
  cy1 += yOff;
  for (int x = cx0; x < cx1; x++)
    for (int y = cy0; y <= cy1; y++) {
      int i = y * 256 + x;
      if (a) canvas->px[i] |= bottomScreen->px[i]; else canvas->px[i] = c;
      if (b) bottomScreen->px[i] = canvas->px[i] | 0x8000; else bottomScreen->px[i] |= canvas->px[i] | 0x8000;
      last = i;
    }
}
inline void Selection::fill(u16 c, bool a, bool b)
{
  if (y0 == y1) rect(x0 * 8, x1 * 8 + 7, y0 * 16 + 15, y1 * 16 + 15, c, a, b);
  else if (y1 - y0 == 1) {
    rect(x0 * 8, right * 8 + 7, y0 * 16 + 15, y0 * 16 + 15, c, a, b);
    rect(left * 8, x1 * 8 + 7, y1 * 16 + 15, y1 * 16 + 15, c, a, b);
  } else if (y1 - y0 > 1)
    for (u8 r = y0; r <= y1; r++) {
      if (r == y0) rect(x0 * 8, right * 8 + 7, y0 * 16 + 15, y0 * 16 + 15, c, a, b);
      else if (r == y1) rect(left * 8, x1 * 8 + 7, y1 * 16 + 15, y1 * 16 + 15, c, a, b);
      else rect(left * 8, right * 8 + 7, r * 16 + 15, r * 16 + 15, c, a, b);
    }
}
// the selection off
inline void Selection::hide()
{
  blinks = false;
  fill(0x7FFF, false, false);
}

// reads an index entry: the word (Thai becomes one byte a letter), cut to `len` characters; with 0 the whole word, then its position and length (big-endian)
inline void Dictionary::parse(int start, u16 len, char *buf)
{
  uint pos = start;
  *entry.word = 0;
  short n = 0;
  while (buf[pos] != 0 && n < 0x80) {
    entry.word[n] = buf[pos];
    pos++;
    n++;
  }
  entry.word[n] = 0;
  char *w = entry.word;
  u16 i = 0, o = 0;
  while (i < (u16)n && o < 0x80) {
    u8 b = w[i];
    if (b < 0x80) {
      w[o] = b;
    } else if (b == 0xE0) {
      i++;
      int v = w[i] << 8;
      i++;
      v += w[i];
      if (w[i - 1] == 0xB8) v -= 0xB7E0;
      else if (w[i - 1] == 0xB9) v -= 0xB8A0;
      w[o] = v;
    }
    o++;
    i++;
  }
  w[o] = 0;
  if (len == 0) {
    entry.pos = 0;
    entry.len = 0;
    entry.pos = (u8)buf[pos + 1] << 24;
    entry.pos += (u8)buf[pos + 2] << 16;
    entry.pos += (u8)buf[pos + 3] << 8;
    entry.pos += (u8)buf[pos + 4];
    entry.len = (u8)buf[pos + 5] << 24;
    entry.len += (u8)buf[pos + 6] << 16;
    entry.len += (u8)buf[pos + 7] << 8;
    entry.len += (u8)buf[pos + 8];
  } else {
    entry.word[len] = 0;
  }
}
void Dictionary::parseEntry(int pos, char *buf) { parse(pos, 0, buf); }

// The lines under the selected text.
void Selection::underlineAll(u16 c)
{
  if (y0 == y1) underline(x0, x1, y0, y0, c);
  else if (y1 - y0 == 1) { underline(x0, right, y0, y0, c); underline(left, x1, y1, y1, c); }
  else if (y1 - y0 > 1)
    for (u8 r = y0; r <= y1; r++) {
      if (r == y0) underline(x0, right, r, r, c);
      else if (r == y1) underline(left, x1, r, r, c);
      else underline(left, right, r, r, c);
    }
}
// Reads the text around `pos` from the file; near the end at least the last 128 characters.
inline void TextView::readBlock(int pos)
{
  int n = size - pos;
  if (n > blockSize) n = blockSize;
  if (n < 0) {
    if (size > 0x80) { n = 0x80; pos = size - 0x80; }
    else { n = size; pos = 0; }
  }
  if (file && n > 0) {
    fseek(file, pos, SEEK_SET);
    fread(block, 1, n, file);
    block[n] = 0;
    strcpy(buf, block);
    textStart = 0;
  }
}

