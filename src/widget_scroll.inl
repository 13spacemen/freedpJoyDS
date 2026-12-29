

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
// STAND-INS of scrollTextUp (scrollStandIn). `gone_` is never written, so the compiler folds its tests away right after inlining; what stays is what they did to its counts.
static int gone_;
#define F3(x) x x x
#define F5(x) x x x x x
static inline void scrollNamesStandIn(unsigned a)
{
  unsigned q = gesture, t = q;
  F5(F3(t = q >> t; t = q << t; t = q >> t;))                      // 45 names that die before PRE: the order of two stack slots; 38 to 48 are right
  if (__builtin_constant_p(q)) asm volatile("" :: "r"(t));
  t = a >> a;                                                      // two that die before `ch`: one compare
  t = a << t;
  if (gone_) asm volatile("" :: "r"(t));
}
#undef F5
#undef F3
// copyRows once more, its start in two loops that never go round
static inline void lastRowsStandIn(Widget *w, u16 *to, u16 *from, short j, int x0, int y0, int x1, int y1)
{
  do { do { w->y = y0; } while (__builtin_expect(gone_, 0)); } while (__builtin_expect(gone_, 0));
  for (; w->y <= y1; w->y++, j++)
    for (w->x = x0; w->x <= x1; w->x++) {
      w->src = w->y * 256 + w->x;
      w->dst = j * 256 + w->x;
      to[w->dst] = from[w->src];
    }
}
#define SCROLL scroll
#define STANDIN 0
#include "scroll.inl"
#undef SCROLL
#undef STANDIN
#define SCROLL scrollStandIn
#define STANDIN 1
#include "scroll.inl"
#undef SCROLL
#undef STANDIN
// the next screenful scrolls in from below (STAND-IN)
inline void Widget::scrollTextUp()
{
  scrollStandIn(true);
}

// the screenful before scrolls in from above
inline void Widget::scrollTextDown()
{
  scroll(false);      // src/scroll.inl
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
  short from, to, line0, line1;   // this order: `to` keeps the older SSA name (compare order in copyText)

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

  for (int once = 0; once < 1; once++) { for (short i = from; i <= last && n < 0x20; n++, i++) to[n] = buf[i]; }
  if (n > 0) to[n - 1] = 0;
}
// copies the word under the pen (STAND-IN)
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
    for (int once = 0; once < 1; once++) end = pos + 0x1f;
    for (int once = 0; once < 1; once++) { for (k = 0, i = pos; i < end && i < textLen && k < 0x20; k++, i++) word[k] = buf[i]; }
  word[k] = 0;
    return;
  }
  for (from = pos; isWord(buf[from]) && from >= 0; from--) ;
  from++;
  for (to = pos; isWord(buf[to]) && to <= textLen; to++) ;
  copyWord(word, buf, from, to);
  if (!one) {
    for (int once = 0; once < 1; once++) { for (from = to; !isWord(buf[from]) && from <= textLen; from++) ; }
    for (to = from; isWord(buf[to]) && to <= textLen; to++) ;
    copyWord(next, buf, from, to);
    for (from = to; !isWord(buf[from]) && from <= textLen; from++) ;
    for (to = from; isWord(buf[to]) && to <= textLen; to++) ;
    copyWord(third, buf, from, to);
  }
  for (int once = 0; once < 1; once++) end = pos + 0x1f;
  *stem = 0;
  for (k = 0, i = pos; i < end && i < textLen && k < 0x20; k++, i++) stem[k] = buf[i];
  stem[k] = 0;
}

