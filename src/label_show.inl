

// a tap on a row of icons, and the icon the pen rests on
void IconBar::tapIcons()
{
  locatePen(*this, fromOrigin);
  if (!tileHit()) return;
  if (tileX >= tx0 && tileX <= tx1 && tileY >= ty0 && tileY <= ty1) {
    if (gesture == 0) column = (tileX - tx0) / 4;
    if (touchHeld) hover = (tileX - tx0) / 4;
    else hover = 0xff;
  }
}

// gives a label a scroll bar
void Label::addScrollBar()
{
  hasScrollBar = true;
  ScrollBar *bar = new ScrollBar(tx1, tx1, ty0, ty1);
  bar->target = this;
  bar->canHold = false;
  bar->held = false;
  scrollBar = bar;
  bar->hasText = false;
  tx1--;
  if (hasSelection) selection->right = tx1;
  if (hasScrollBar) scrollBar->total = textLen;
}

// draws a label and its scroll bar
void drawLabel(Label *l)
{
  l->eraseBox();
  l->drawText();
  l->drawBox();
  if (l->hasScrollBar) l->scrollBar->draw();
}

// takes a mark off the screen
inline void Selection::erase()
{
  int xa = left * 8, xb = right * 8 + 7, ya = top * 16 + yOff, yb = bottom * 16 + 15 + yOff;
  for (int x = xa; x < xb; x++)
    for (int y = ya; y <= yb; y++) {
      int i = y * 256 + x;
      canvas->px[i] = 0;
      bottomScreen->px[i] |= 0x8000;
      last = i;
    }
}
// hides a label with its selection and scroll bar
void Label::hide()
{
  visible = false;
  if (hasSelection) {
    Selection *m = selection;
    m->visible = false;
    m->erase();
  }
  eraseBox();
  if (hasScrollBar) {
    scrollBar->visible = false;
    scrollBar->draw();
    scrollBar->total = textLen;
  }
}

inline void Console::useTop(Canvas *screen)
{
  onTop = true;
  hasFirstRow = true;
  px = screen->px;
  firstRow = 10;
  canvas = screen;
}
inline void Console::useBottom(Canvas *screen)      // the canvas is set by the caller
{
  onTop = false;
  hasFirstRow = false;
  px = screen->px;
}
// Draws one 8x16 character: with its paper, or (`over`) over what is there, which keeps what is already drawn in the text colour.
inline void Console::glyph(int cx, u8 cy, short c, const u16 *font, u16 fg, u16 bg, bool under, bool over)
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
      if (over) {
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
static inline bool isLatin(u8 c) { if (c >= 0x20 && c <= 0x7e) return true; return false; }
static inline bool isThai(u8 c) { if (c >= 0xa1 && c <= 0xfb) return true; return false; }
inline void Widget::putChar(u8 cx, u8 cy, u8 c, u16 fg, u16 bg, bool under)
{
  int i;
  if (isLatin(c)) { font = latinFont; i = (c - 0x20) * 17 + 1; }
  else if (isThai(c)) { font = thaiFont; i = (c - 0xa1) * 17 + 1; }
  else i = 0;
  glyph(cx, cy, i, font, fg, bg, under);
}
// characters a..b-1 of the top screen's line 11 blanked
inline void TextView::blankTop(int a, int b)
{
  for (int i = a; i < b; i++) {
    useTop();
    putChar(i, 11, ' ', fg, bg, underline);
    useBottom();
    canvas = bottomScreen;
  }
}
// hides a text view and clears its page number
void hideTextView(Label *l)
{
  TextView *w = (TextView *)l;

  l->hide();
  w->eraseBox();
  w->cornerColumn = 0x17;
  w->blankTop(0x14, 0x20);
  if (w->hasScrollBar) {
    w->scrollBar->visible = false;
    w->scrollBar->draw();
    w->scrollBar->total = w->textLen;
    w->scrollBar->canHold = true;
  }
}

// shows a label
void Label::show()
{
  visible = true;
  if (hasSelection) selection->visible = 1;
  draw();
  if (hasScrollBar) {
    scrollBar->visible = true;
    scrollBar->draw();
    scrollBar->total = textLen;
    scrollBar->held = false;
    scrollBar->heldFrames = 0;
  }
}

// shows or hides the recorders
inline void JoypadPage::showRecorders(bool v)
{
  if (v) {
    recBar[0]->show();
    recText[0]->show();
    recBar[1]->show();
    recText[1]->show();
  }
  else {
    recBar[0]->hide();
    recText[0]->hide();
    recBar[1]->hide();
    recText[1]->hide();
  }
}
// hides everything on the joypad page
void JoypadPage::hide()
{
  visible = false;
  mouse->hide();
  cpad->hide();
  cstick->hide();
  ask->close();
  showRecorders(false);
  unusedLabel->hide();
  keys->hide();
  slotText->hide();
  url->hide();
  servers->hide();
  networkStatus->hide();
  activity->hide();
  info->hide();
  menu->hide();
  showUrl();
  log->hide();
  showSettings();
  showControls();
}

inline void PageIcons::copyImage(const u16 *img, int x, int y, int w, int h)
{
  unsigned k = 0;
  for (int j = y; j != y + h; j++) {
    unsigned o = j * 256 + x;
    for (int i = 0; i < w; i++) canvas->px[o + i] = img[k++] | 0x8000;
  }
}
inline void PageIcons::drawImages(const u16 *a, const u16 *b, const u16 *c)
{
  if (visible) {
    eraseBox();
    copyImage(a, tx0 * 8 + 24, ty0 * 16, 64, 64);
    copyImage(b, tx0 * 8 + 96, ty0 * 16, 64, 64);
    copyImage(c, tx0 * 8 + 168, ty0 * 16, 64, 64);
    drawBox();
  }
}
inline void DictionaryPage::show(bool v)
{
  visible = false;
  setLabelVisible(input, v); setLabelVisible(meaning, v);
  if (!keysHidden) keys->hide();
  setLabelVisible(history, v); setLabelVisible(matches, v);
  menu->hide(); upperBar->hide(); lowerBar->hide();
}
inline void MainScreen::showPage(u8 p, const u16 *a, const u16 *b, const u16 *c)
{
  if (visible) {
    eraseBox();
    title->draw();
    log->draw();
    about->draw();
    icons->drawImages(a, b, c);
    bar->drawIcons();
  }
  page = p;
  if (p != 0) fill(p);
}
inline void MainScreen::setPage(u8 p) { showPage(p, pageTextIcon, pageDictionaryIcon, pageJoypadIcon); }
// shows the start page
void MainScreen::showStartPage()
{
  visible = true;
  title->show();
  log->show();
  about->show();
  icons->visible = true;
  icons->drawImages(pageTextIcon, pageDictionaryIcon, pageJoypadIcon);
  bar->show();
  readerPage->setVisible(0);
  dictionaryPage->show(false);
  joypadPage->setJoypadVisible(0);
  setPage(0);
}

