

// gives every other line of a list a colour
inline void Label::colourLines()
{
  if (styled) {
    short n = textLen;
    styles->clear();
    styleTo = -1;
    short i = 0;
    short start = 0;
    bool on = false;
    for (; i < n; i++) {
      char c = buf[i];
      if (c == '\n' || c == '\0') {
        short color;
        if (on) { on = false; color = 0; } else { on = true; color = 0x7CE0; }
        addStyle(start, i, color, 0x7FFF, false);
        start = i + 1;
      }
    }
  }
  draw();
}

// shows or hides the file browser
inline void FileBrowser::redraw()
{
  if (visible) {
    directoryList->colourLines();
    fileList->colourLines();
  }
}
ROM_BODY inline void FileBrowser::setVisible(bool v)
{
  visible = v;
  setLabelVisible(directoryList, v);
  setLabelVisible(fileList, v);
  ask->close();
  if (v) redraw();
  else eraseBox();
}

// the file browser: directories on the left, files on the right
inline FileBrowser::FileBrowser(u8 x0, u8 x1, u8 y0, u8 y1) : Widget(x0, x1, y0, y1)
{
  directory = new char[0x100];
  message = new char[0x100];
  unusedText = new char[0x100];
  fileName = new char[0x100];
  error = new char[0x100];
  unusedText2 = new char[0x100];
  question = new char[0x100];
  lastDirectory = new char[0x100];
  wentUp = false;
  *fileName = 0;
  *directory = 0;
  *question = 0;
  directoryList = new WordList(x0, x1, y0, y0 + (y1 - y0) / 2 - 1);
  directoryList->addScrollBar();
  directoryList->styled = true;
  fileList = new WordList(x0, x1, y0 + (y1 - y0) / 2, y1);
  fileList->addScrollBar();
  fileList->styled = true;
  ask = new AskBox(this);
  path = new char[0x100];
  strcpy(directory, "/");
  *path = 0;
  strncpy(directory, settings.dir, 0x80);
  dir = opendir(directory);
  if (!dir) strncpy(directory, "/", 0x80);
  listDirectory();
  redraw();
}

inline void IconBar::setVisible(bool v)
{
  visible = v;
  if (v) drawIcons(); else eraseBox();
}
inline void FileBrowser::clear() { *message = 0; *error = 0; }
inline void FileBrowser::setPath(char *s) {  *path = 0; appendText_ool(path, 0x100, s); }
inline void FileBrowser::setName(char *s) {  *fileName = 0; appendText_ool(fileName, 0x100, s); }
inline void TextView::show(bool v)
{
  setLabelVisible(this, v);
  if (v) {
    redraw();
  }
  else {
    eraseBox();
    cornerColumn = 0x17;
    blankTop(0x14, 0x20);
  }
  if (hasScrollBar) {
    scrollBar->visible = v;
    scrollBar->draw();
    scrollBar->total = textLen;
    scrollBar->canHold = true;
  }
}
static inline int placeOf(char *name)
{
  int pos = 0;
  for (int i = 1; i < 20; i++)
    if (!strcmp(settings.places[i].name, name)) pos = settings.places[i].pos;
  return pos;
}
static inline int placeInText(char *name)
{
  int pos = 0, i = 1;
  do {
    if (!strcmp(settings.places[i].name, name)) pos = settings.places[i].pos;
    i++;
  } while (i < 20);
  return pos;
}
inline void ReaderPage::redraw()
{
  if (visible) {
    view->redraw();
    menu->drawIcons(); wordBar->drawIcons(); readBar->drawIcons();
    browser->redraw();
    phrases->colourLines();
    words->colourLines();
    passedText->draw();
    if (passedTitle->visible) drawLabel(passedTitle);
  }
}
inline void ReaderPage::showContents(bool v)
{
  // the text that was open last
  if (openLast && settings.file[0] && !showsDictionary) {
    openLast = false;
    *selected = 0;
    appendText_ool(selected, 0x100, settings.dir);
    appendText_ool(selected, 0x100, settings.file);
    browser->clear();
    browser->setPath(selected);
    browser->setName(settings.file);
    view->openText(selected, placeInText(settings.file));
    *selected = 0;
    openAtStart = true;
  }
  if (showsDictionary) {
    hideTextView_ool(view);
    browser->setVisible(false);
    phrases->hide(); words->hide();
    passedText->show_ool(); passedTitle->show_ool();
  }
  else {
    passedText->hide();
    if (!full[0]) {
      if (view->isOpen) view->show(v);
      else browser->setVisible(v);
    }
    else meaning->draw();
  }
}
// shows or hides the reader page
inline void ReaderPage::setVisible(bool v)
{
  visible = v;
  menu->setVisible(v); wordBar->setVisible(v); readBar->setVisible(v);
  // hides the page
  hideTextView(view);
  phrases->hide(); words->hide(); passedText->hide(); passedTitle->hide();
  setLabelVisible(meaning, v); setLabelVisible(title, v); setLabelVisible(fileName, v);
  if (v) {
    redraw();
    showContents(v);
  }
  else eraseBox();
}

inline void WordList::showWords()
{
  visible = true;
  if (hasSelection) selection->visible = 1;
  if (isVisible()) drawAll();
  if (hasScrollBar) {
    scrollBar->visible = true;
    scrollBar->draw();
    scrollBar->total = textLen;
    scrollBar->held = false;
    scrollBar->heldFrames = 0;
  }
}
inline void DictionaryPage::redraw()
{
  input->draw();
  keys->drawKeyboard();
  history->colourLines();
  matches->colourLines();
  meaning->draw();
  menu->drawIcons();
  upperBar->drawIcons();
  lowerBar->drawIcons();
}
inline void WordList::refill()
{
  putText_ool(words->join());
  colourLines();
}
// shows the dictionary page (STAND-IN)
void DictionaryPage::showPage()
{
  visible = true;
  input->show();
  meaning->show();
  if (!keysHidden) {
    keys->show();
  }
  history->showWords();
  history->refill();
  matches->show();
  menu->show();
  upperBar->show();
  lowerBar->show();
  if (gone_) ((MainScreen *)this)->showStartPage();   // STAND-IN: never called, but GCC orders the functions by it
  if (visible) redraw();
}

