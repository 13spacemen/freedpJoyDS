

// appends to a text, up to the buffer's size
void appendText(char *dst, uint cap, const char *src)
{
  int n = ::strlen(dst);
  int room = cap - n;
  if (n + ::strlen(src) <= cap)
    ::strcat(dst, src);
  else if (room > 0)
    ::strncat(dst, src, room);
}
// the same, never copied into its caller
__attribute__((noinline, noclone)) void appendText_ool(char *dst, uint cap, const char *src) { appendText(dst, cap, src); }

// adds a word to a list; an older entry with the same word goes, and the oldest when it is full (STAND-IN)
inline void StringList::addWord(const char *word)
{
  int pos = 0, i;
  bool dup = false;
  if (store->count >= 0x7E) {
    for (i = 0; i < store->count && !found; i++) {
      get(i);
      order = __builtin_strcasecmp(word, item);
      if (order == 0) dup = true;
    }
    if (!dup) { int k = freeSlot(); if (k != -1) remove(k); }
  }
  int start = ::strlen(store->text);
  if (!(__builtin_expect(::strlen(store->text) + ::strlen(word) <= 0x400, 1) && *word != 0 && store->count < 0x7E) && !dup) return;
  pos = 0;
  found = false;
  for (i = 0; i < store->count && !found; i++) {
    get(i);
    order = __builtin_strcasecmp(word, item);
    if (order > 0) pos = i + 1;
    else if (order == 0) found = true;
  }
  if (found && moveUp) {
    get(i - 1);
    remove(i - 1);
    start = ::strlen(store->text);
    found = false;
    pos = i - 1;
  }
  if (found) return;
  if (newestFirst) pos = 0;
  appendText(store->text, 0x400, word);
  appendText(store->text, 0x400, "\n");
  store->count++;
  for (int k = store->count; k > pos; k--) store->starts[k] = store->starts[k - 1];
  store->starts[pos] = start;
}

// writes the settings to the card
void saveSettings(void)
{
  FILE *f = fopen("/edicpop/edicpop.ini", "wb");
  if (f != 0) {
    fseek(f, 0, SEEK_SET);
    fwrite(&settings, 1, sizeof settings, f);
    fclose(f);
  }
}

// where the pen is inside a widget, in pixels and in 8x16 cells
bool locatePen(ScreenPart &w, int fromText)
{
  if (fromText) { tileRawX = cursor.x - w.xOff; tileRawY = cursor.y - w.yOff; }
  else { tileRawX = cursor.x; tileRawY = cursor.y; }
  tileX = -1;
  tileY = -1;
  if (gesture == 5) {
    w.penX = tileRawX / 8;
    w.penY = tileRawY / 16;
  }
  if (gesture == 0 || gesture == 4) {
    w.pressX = tileRawX / 8;
    w.pressY = tileRawY / 16;
    w.penX = w.pressX;
    w.penY = w.pressY;
  }
  if (tileRawX == 0) return false;
  if (tileRawY == 0) return false;
  tileX = tileRawX / 8;
  tileY = tileRawY / 16;
  return true;
}

inline Widget::Widget(u8 x0, u8 x1, u8 y0, u8 y1)
{
  style = 0;
  lineLen = new short[50];
  textCopy = new char[0x20];
  copy1 = new char[0x20];
  copy2 = new char[0x20];
  text = new char[0x200];
  stem = new char[0x20];
  line = new char[0x20];
  picked = new char[0x80];
  bufSize = 0x2800;
  bx0 = x0;
  bx1 = x1;
  by0 = y0;
  by1 = y1;
  tx0 = x0;
  tx1 = x1;
  ty0 = y0;
  ty1 = y1;
  textStart = 0;
  textLen = 0;
  textEnd = 0;
  visible = false;
  buf = new char[bufSize];
  oldBuf = new char[bufSize];
  *oldBuf = 0;
  *buf = 0;
  *picked = 0;
  *textCopy = 0;
  *copy1 = 0;
  *copy2 = 0;
  *text = 0;
  backMarks = 0;
  marks = 0;
  yOff = 0;
  xOff = 0;
  trans = false;
  wentBack = false;
  fromOrigin = 0;
  styles = new StyleList;
  styled = false;
  styleTo = -1;
  plainFg = 0;
  plainBg = 0x7FFF;
  plainUnderline = false;
  fg = 0;
  bg = 0x7FFF;
  underline = false;
  color = 0x7FFF;
  frameColor = 0x14A5;
  more = true;
  foundBreak = false;
  atBreak = false;
}

// a line between any two points
inline void Widget::drawLine(int x1, int y1, int x2, int y2, int color)
{
  int yStep = SCREEN_WIDTH;
  int xStep = 1;
  int xDiff = x2 - x1;
  int yDiff = y2 - y1;
  int errorTerm = 0;
  int offset = y1 * SCREEN_WIDTH + x1;
  int i;

  if (yDiff < 0) { yDiff = -yDiff; yStep = -yStep; }
  if (xDiff < 0) { xDiff = -xDiff; xStep = -xStep; }
  if (xDiff > yDiff) {
    for (i = 0; i < xDiff + 1; i++) {
      u16 *px = canvas->px;
      if (!trans) px[offset] = (u16)(color | 0xFFFF8000);
      else px[offset] |= (u16)(color | 0xFFFF8000);
      offset += xStep;
      errorTerm += yDiff;
      if (errorTerm > xDiff) { errorTerm -= xDiff; offset += yStep; }
    }
  }
  else {
    for (i = 0; i < yDiff + 1; i++) {
      u16 *px = canvas->px;
      px[offset] |= (u16)(color | 0xFFFF8000);
      offset += yStep;
      errorTerm += xDiff;
      if (errorTerm > yDiff) { errorTerm -= yDiff; offset += xStep; }
    }
  }
}

// moves on to the next character cell
inline void Widget::advance(int c)
{
  cx++;
  if (cx > tx1 || c == 10) {
    if (!wentBack) {
      lineLen[cy - ty0] = cx - tx0 + marks - backMarks;
      marks = 0;
      backMarks = 0;
    }
    cy++;
    cx = tx0;
    if (!hasNextLine && pos < textLen - 1) { nextLine = pos + 1 - textStart; hasNextLine = true; }
    if (cy <= ty1) shown = pos;
  }
}
inline void Widget::advanceCell(int c)
{
  advance(c);
}

// clears the widget's box
inline void Widget::eraseBox()
{
  short top = by0 * 16, bottom = by1 * 16 + 15;
  u16 paper = color;
  short left = bx0 * 8, right = bx1 * 8 + 7;
  for (int x = left; x <= right; x++)
    for (int y = top; y <= bottom; y++) canvas->px[y * 256 + x] = paper | 0x8000;
}

// appends to the widget's text buffer if it fits
inline void Widget::append(const char *s)
{
  if (strlen(s) + textLen < bufSize) {
    strcat(buf, s);
    textEnd = textLen = strlen(buf);
  }
}

// draws the text
inline void Widget::styleAt(int p)
{
  u8 found = 0;
  for (style = ((StyleWalk *)styles)->begin(); style < ((StyleWalk *)styles)->end() && !found; style++)
    if (style->from <= p && (style->to > p || style->to == p)) {
      styleFrom = style->from;
      styleTo = style->to;
      underline = style->underline;
      fg = style->fg;
      bg = style->bg;
      found = 1;
    }
  if (!found) {
    styleFrom = -1;
    styleTo = -1;
    underline = plainUnderline;
    fg = plainFg;
    bg = plainBg;
  }
}
#define GLYPH glyphOver
#define OVER 1
#include "glyph.inl"
inline void Widget::putCharOver(u8 cx, u8 cy, u8 c, u16 fg, u16 bg, bool under)
{
  int i;
  if (!isLatin(c) && !isThai(c)) i = 0;
  else if (isThai(c)) { font = thaiFont; i = (c - 0xa1) * 17 + 1; }
  else { font = latinFont; i = (c - 0x20) * 17 + 1; }
  glyphOver(cx, cy, i, font, fg, bg, under);
}
inline void Widget::stepBackMark() {
  if (cx == tx0 && cy > ty0) {
    cx = tx1;
    cy--;
    lineLen[cy - ty0]++;
    wentBack = true;
    backMarks++;
  }
  else if (cx >= tx0) { cx--; wentBack = false; }
}
inline void Widget::drawText()
{
  u16 i;

  pos = textStart;
  hasLineBefore = false;
  hasNextLine = false;
  nextLine = 0;
  shown = 0;
  cy = ty0;
  cx = tx0;
  caretX = 0xff;
  caretY = 0xff;
  wentBack = false;
  for (i = 0; ty1 - ty0 >= i; i++) lineLen[i] = 0;
  if (textEnd == 0) { caretX = tx0 - 1; caretY = ty0; }
  while (cy <= ty1 && buf[pos] != 0) {
    if (pos == textEnd - 1) { caretX = cx + marks + 1 - tx0; caretY = cy; }
    else if (pos == textEnd) { caretX = cx + marks - tx0; caretY = cy; }
    u8 c = buf[pos];
    if (styled) styleAt(pos);
    if (c == 1) {
      pos++;
      if (buf[pos] == 1) {
        drawChar(*this, cx, cy, 0x23, symbolsFont, 0x3def, 0x7fff, false);
        advanceCell(1);
        drawChar(*this, cx, cy, 0x34, symbolsFont, 0x3def, 0x7fff, false);
        advanceCell(1);
      }
      else if (buf[pos] == 2) {
        drawChar(*this, cx, cy, 0x45, symbolsFont, 0x3def, 0x7fff, false);
        advanceCell(2);
        drawChar(*this, cx, cy, 0x56, symbolsFont, 0x3def, 0x7fff, false);
        advanceCell(2);
      }
    }
    else {
      if (!spacing(c)) {
        stepBackMark();
        marks++;
      }
      if (isLatin(c) || isThai(c)) putCharOver(cx, cy, c, fg, bg, underline);
      advance(c);
    }
    pos++;
    if (buf[pos] == 0) { lineLen[cy - ty0] = cx + marks - tx0; marks = 0; }
  }
  shown = 0;
  for (i = 0; i < cy - ty0; i++) shown += lineLen[i];
  if (cy < ty1) shown += lineLen[i];
  more = buf[pos] != 0;
}

inline void rowLine(Canvas *&canvas, bool &trans, int y, int x0, int x1, int color)
{
  for (int x = x0; x <= x1; x++)
  {
    int i = y * 256 + x;
    if (trans) canvas->px[i] |= color | 0xFFFF8000;
    else canvas->px[i] = color | 0xFFFF8000;
  }
}
inline void columnLine(Canvas *&canvas, bool &trans, int x, int y0, int y1, int color)
{
  for (int y = y0; y <= y1; y++)
  {
    unsigned i = y * 256 + x;
    if (trans) canvas->px[i] |= color | 0xFFFF8000;
    else canvas->px[i] = color | 0xFFFF8000;
  }
}
inline void Widget::hline(int y, int x0, int x1, int color) { rowLine(canvas, trans, y, x0, x1, color); }
inline void Widget::vline(int x, int y0, int y1, int color) { columnLine(canvas, trans, x, y0, y1, color); }
// the frame around the widget's box
inline void Widget::drawBox()
{
  hline(by0 * 16, bx0 * 8 + 1, bx1 * 8 + 6, frameColor);
  hline(by1 * 16 + 15, bx0 * 8 + 1, bx1 * 8 + 6, frameColor);
  vline(bx0 * 8, by0 * 16 + 1, by1 * 16 + 14, frameColor);
  vline(bx1 * 8 + 7, by0 * 16 + 1, by1 * 16 + 14, frameColor);
}

