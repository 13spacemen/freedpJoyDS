
// fills the file browser with the directories and files of a path
inline void FileBrowser::listDirectory()
{
  dirent *e;

  dir = opendir(directory);
  if (dir) {
    strcpy(message, directory);
    directoryList->putText_ool("..\n");
    fileList->putText_ool("");
    directories.clear();
    files.clear();
    while ((entry = e = readdir(dir)) != 0) {
      if (strcmp(".", e->d_name) != 0 && strcmp("..", e->d_name) != 0) {
        if (e->d_type == DT_REG) files.addWord(e->d_name);
        else directories.addWord(e->d_name);
      }
    }
    directoryList->print(directories.join("\1\1"));
    fileList->print(files.join("\1\2"));
    closedir(dir);
  }
  else {
    puts("opendir() failure; terminating");
    *error = 0;
    appendText(error, 0x100, "can't open-");
    appendText(error, 0x100, directory);
    splitPath(this);
  }
}

// splits a path into directory and name
void splitPath(FileBrowser *f)
{
  short i = strlen(f->directory) - 2;
  while (f->directory[i] != '/' && i > 0) i--;
  short start = i + 1, j, k;
  for (j = start; k = j - start, j < strlen(f->directory) - 1; j++) f->lastDirectory[k] = f->directory[j];
  f->lastDirectory[k] = 0;
  f->directory[start] = 0;
  if (start == 0) strcpy(f->directory, "/");
}
void splitPath_ool(FileBrowser *f) { splitPath(f); }
inline TextView::TextView(u8 x0, u8 x1, u8 y0, u8 y1) : Label(x0, x1, y0, y1)
{
  cornerColumn = 0;
  size = 0;
  filePos = 0;
  blockSize = 0x200;
  block = new char[blockSize];
  *block = 0;
  isOpen = false;
}

// opens a text at a position
inline void TextView::openText(const char *path, int start)
{
  ScrollBar *bar;
  int pos = start;

  file = fopen(path, "rb");
  if (file) {
    fseek(file, 0, SEEK_END);
    size = ftell(file);
    textLen = size;
    if (hasScrollBar) *(int *)((char *)scrollBar + 0x17c) = size;   // the scroll bar's total
    if (pos < 0) pos = 0;
    if (pos > size) pos = size;
    filePos = pos;
    if (hasScrollBar) {
      bar = scrollBar;
      bar->pos = filePos;
      if (!bar->held) bar->draw();
    }
    if (size > 0) readBlock(filePos);
    else {
      *block = 0;
      strcpy(buf, block);
      textStart = 0;
    }
    isOpen = true;
  }
  else {
    size = 0;
    textLen = 0;
    if (hasScrollBar) {
      bar = scrollBar;
      bar->total = 0;
      bar->pos = 0;
      if (!bar->held) bar->draw();
    }
    printf("file not found");
    isOpen = false;
  }
}

// the place in the text as "12/345", in the corner of the top screen (STAND-IN)
static int lastColumn = 0x20;
inline void TextView::drawPosition(int blank)
{
  char s[50];
  int col;

  cornerColumn = 0x17;
  for (col = 0x14; col < lastColumn; col++) {
    useTop();
    putChar(col, 11, ' ', fg, bg, underline);
    useBottom();
    canvas = bottomScreen;
  }
  if (!blank) {
    s[0] = 0;
    sprintf(s, "%d/%d", filePos, size);
    uint n = ::strlen(s);
    if (n > 11) sprintf(s, "%d/%dk", filePos, size / 1000);
    n = ::strlen(s);
    if (n > 11) sprintf(s, "%d/%0.1fM", filePos, size * 0.000001);
    n = ::strlen(s);
    col--;
    for (int i = n - 1; col >= 0x14 && i >= 0; i--, col--) {
      useTop();
      putChar(col, 11, s[i], fg, bg, underline);
      useBottom();
      canvas = bottomScreen;
    }
  }
}

// the page scrolls in from the back picture
static inline void pageTurn(TextView *q)
{
  Widget *w = q;
  q->canvas = bottomScreen + 1;
  q->eraseBox();
  q->drawText();
  u16 y0 = q->ty0 * 16 + 1, x0 = q->tx0 * 8 + 1, y1 = q->ty1 * 16 + 14, x1 = q->tx1 * 8 + 6;
  w->pageBack(x0, y0, x1, y1);
  if (w->onTop) q->canvas = &topScreen; else q->canvas = bottomScreen;
}
// STAND-INS, see above
static inline void idleStandIn(int n) { for (int i = n; i > 0; i--) if (gone_) asm volatile(""); }
static inline void lateStandIn(unsigned a, unsigned b, unsigned c)
{
  unsigned t = a >> a;
  if ((a + b) + c != (a + c) + b) asm volatile("" :: "r"(t));
}
// a page back, across the blocks of the file (STAND-IN)
inline void TextView::scrollBack()
{
  int old = filePos;
  if (old <= 0) return;
  filePos = old - blockSize;
  if (filePos < 0) filePos = 0;
  readBlock(filePos);
  char *s = block;
  int start = strlen(s) - 1;
  int last = 0;
  u16 row = 0;
  int z = 0;                          // STAND-IN
  atBreak = false; foundBreak = false;
  pos = start;
  int sum = ty1 + ty0;
  int mid = sum >> 1;
  caretX = tx0; caretY = ty1;
  while (pos >= 0 && caretY >= mid) {
    u8 c = s[pos];
    bool end = false;    // a line ends here
    u8 turn = 0;         // a new line starts: 2 at a break, 1 at the edge
    if (c == '\n') { end = true; turn = 2; }
    else if (caretX > tx1 || pos == 0) { turn = 1; end = pos == 0; }
    else if (isLatin(c) || isThai(c)) caretX++;
    if (turn) { caretY--; caretX = tx0; }
    if (end && pos != start) { foundBreak = true; row = caretY; last = pos; z = c; }
    if (end && pos == start) { atBreak = true; if (turn == 2) idleStandIn(z); }     // `z`, `idle`: STAND-INS
    pos--;
  }
  if (foundBreak && pos >= 0) { pos = last; caretY = row; }
  if (foundBreak && atBreak) { caretY = sum - 1 - caretY; textRow = caretY; }
  filePos = old - (blockSize - pos);
  if (filePos <= 0) filePos = 0; else filePos++;
  readBlock(filePos);
  if (foundBreak && atBreak) {
    if (visible) {
      scrollTextDown();
      if (hasScrollBar) if (hasScrollBar) scrollBar->draw();
      drawPosition(0);
    }
  }
  else if (visible) {
    pageTurn(this);
    lateStandIn(sum, mid, old);                        // STAND-IN
    drawBox();
    if (hasScrollBar) scrollBar->draw();
    drawPosition(0);
  }
  if (hasScrollBar) {
    ScrollBar *bar = scrollBar;
    bar->held = false;
    bar->heldFrames = 0;
    bar = scrollBar;   // not moveBar(): using it here changes the order of the unit's functions
    bar->pos = filePos;
    if (!bar->held) bar->draw();
  }
  if (hasSelection) {
    Selection *o = selection;
    o->blinks = false;
    o->unmark(0);
  }
}

// a page forward, across the blocks of the file
inline void TextView::scrollOn()
{

  filePos += shown;
  if (filePos > textLen) filePos = textLen;
  else {
    readBlock(filePos);
    if (visible) {
      scrollTextUp();
      if (hasScrollBar) scrollBar->draw();
      drawPosition(0);
    }
  }
  if (hasScrollBar) {
    ScrollBar *bar = scrollBar;
    bar->held = false;
    bar->heldFrames = 0;
    bar = scrollBar;
    bar->pos = filePos;
    if (!bar->held) bar->draw();
  }
  if (hasSelection) {
    selection->hide();
  }
}

// The scroll bar follows the text, and the selection goes. Methods, each inlined from one call.
inline void TextView::moveBar()
{
  ScrollBar *bar = scrollBar;
  bar->pos = filePos;
  for (int once = 0; once < 1; once++) { if (!bar->held) bar->draw(); }
}
inline void TextView::moved()
{
  if (hasScrollBar) moveBar();
  if (hasSelection) {
    selection->hide();
  }
}
inline void TextView::redraw()
{
  if (visible) {
    if (visible) drawAll();
    for (int once = 0; once < 1; once++) { if (hasScrollBar) scrollBar->draw(); }
    drawPosition(0);
  }
}
// shows the text from a position in the file (STAND-IN)
inline void TextView::showFrom(int to)
{

  for (int once = 0; once < 1; once++) filePos = to;
  for (int once = 0; once < 1; once++) { if (filePos < 0) filePos = 0; else if (filePos > textLen) filePos = 0; }
  // readBlock(), written out
  int pos = filePos, n = size - pos;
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
  redraw();
  moved();
}

