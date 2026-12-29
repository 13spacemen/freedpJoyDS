

// Rows y0..y1 of `from` to the rows from j on; one step of the scroll, up or down by s rows (the rows that come free are filled).
inline void Widget::copyRows(u16 *to, u16 *from, short j, int x0, int y0, int x1, int y1)
{
  for (y = y0; y <= y1; y++, j++)
    for (x = x0; x <= x1; x++) {
      src = y * 256 + x;
      dst = j * 256 + x;
      to[dst] = from[src];
    }
}
inline void Widget::upBy(u16 *to, u8 s, short bottom, int x0, int y0, int x1)
{
  for (y = y0; y <= bottom; y++)
    for (x = x0; x <= x1; x++) {
      src = y * 256 + x;
      dst = (y + s) * 256 + x;
      if (y >= bottom - s) to[src] = fill; else to[src] = to[dst];
    }
}
inline void Widget::downBy(u16 *to, u8 s, const int & pos, int x0, int x1, int y1)
{
  for (y = y1; y >= pos; y--)
    for (x = x0; x <= x1; x++) {
      src = y * 256 + x;
      dst = (y - s) * 256 + x;
      if (y <= pos + s) to[src] = fill; else to[src] = to[dst];
    }
}
// The text scrolls by a screenful: up, or down as far as `textRow`.
inline void Widget::scroll(bool up)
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
  } else {
    while (pos <= end && anim) {
      downBy(px, speed, pos, x0, x1, y1);
      short from = y0 + end - pos;
      copyRows(px, back, y0, x0, from, x1, end);
      pos += speed;
      if (gesture == 2) { speed <<= 2; gesture = -1; }
      if (pos % step == 0) swiWaitForVBlank();
    }
    if (pos <= end && anim) swiWaitForVBlank();
  }
  copyRows(px, back, y0, x0, y0, x1, y1);
  canvas = onTop ? &topScreen : bottomScreen;
  drawBox();
}
// the next screenful scrolls in from below
inline void Widget::scrollTextUp()
{
  scroll(true);
}

// the screenful before scrolls in from above
inline void Widget::scrollTextDown()
{
  scroll(false);
}

// copies the text between two cells
inline bool Widget::spacing(u8 c)
{
  return !(c == 0xD1 || (c >= 0xD4 && c <= 0xDA) || (c >= 0xE7 && c <= 0xEE));
}
inline short Widget::charAt(u8 y, u8 x)
{
  short *line = lineLen;
  u8 left = tx0, top = ty0;
  u8 row = y - top, col = x - left;
  short p = -1, n = 0;
  u16 i;

  for (i = 0; i < row; i++) n += line[i];
  if (col < line[i]) p = n + col;
  return p;
}
inline void Widget::copyText(short from, short to)
{
  short i;

  for (i = 0; (from <= to || !spacing(buf[from])) && i != 0x200; i++, from++) text[i] = buf[from];
  text[i] = 0;
}
inline char *Widget::copyCells(u8 x0, u8 x1, u8 y0, u8 y1)
{
  u8 left, right, top, bottom;
  short from, to, line0, line1;

  *text = 0;
  if (y1 > y0) { top = y0; bottom = y1; left = x0; right = x1; }
  else if (y1 == y0) {
    top = y0; bottom = y1;
    if (x0 > x1) { left = x1; right = x0; }
    else { left = x0; right = x1; }
  }
  else { top = y1; bottom = y0; left = x1; right = x0; }
  line0 = charAt(top, 0);
  from = charAt(top, left);
  line1 = charAt(bottom, 0);
  to = charAt(bottom, right);
  if (from != -1) {
    from += textStart;
    for (; line0 <= from; line0++) if (!spacing(buf[line0])) from++;
    for (; line1 <= to; line1++) if (!spacing(buf[line1])) to++;
    copyText(from, to);
  }
  return text;
}

static inline bool isWord(u8 c)
{
  return (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || c == '-' || c == '.' || c == '\'' || c == '!';
}
static inline void copyWord(char *to, char *&buf, short from, short last)
{
  short n = 0;

  for (short i = from; i <= last && n < 0x20; n++, i++) to[n] = buf[i];
  if (n > 0) to[n - 1] = 0;
}
// copies the word under the pen
inline void Widget::pickWord(u8 y, u8 x, int one)
{
  char *word, *next, *third;
  short pos, first, from, to, end, i, k;

  if (one) { word = line; next = 0; third = 0; *word = 0; }
  else { word = textCopy; next = copy1; third = copy2; *word = 0; *next = 0; *third = 0; }
  pos = charAt(y, x);
  if (pos == -1) { textEnd = textLen; return; }
  textEnd = pos + textStart;
  pos += textStart;
  first = charAt(y, 0) + textStart;
  for (; first <= pos; first++) if (!spacing(buf[first])) pos++;
  if (buf[pos] & 0x80) {
    end = pos + 0x1f;
    for (k = 0, i = pos; i < end && i < textLen && k < 0x20; k++, i++) word[k] = buf[i];
  word[k] = 0;
    return;
  }
  for (from = pos; isWord(buf[from]) && from >= 0; from--) ;
  from++;
  for (to = pos; isWord(buf[to]) && to <= textLen; to++) ;
  copyWord(word, buf, from, to);
  if (!one) {
    for (from = to; !isWord(buf[from]) && from <= textLen; from++) ;
    for (to = from; isWord(buf[to]) && to <= textLen; to++) ;
    copyWord(next, buf, from, to);
    for (from = to; !isWord(buf[from]) && from <= textLen; from++) ;
    for (to = from; isWord(buf[to]) && to <= textLen; to++) ;
    copyWord(third, buf, from, to);
  }
  end = pos + 0x1f;
  *stem = 0;
  for (k = 0, i = pos; i < end && i < textLen && k < 0x20; k++, i++) stem[k] = buf[i];
  stem[k] = 0;
}

