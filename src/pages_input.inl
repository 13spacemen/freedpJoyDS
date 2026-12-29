

inline void clearStyles(StyleList **styles, int *to) { (*styles)->clear(); *to = -1; }
// an English word into the label l, as englishInto
inline char *lookUpEnglish(Dictionary *d, Label *l, char *s, int stem)
{
  d->out = l;
  clearStyles(&l->styles, &l->styleTo);
  return d->translateEnglish(s, stem);
}

// shows the meaning of the word picked in a list
inline void ReaderPage::showMeaning(Label *list)
{
  if (*list->picked) {
    title->putText_ool(list->picked);
    title->draw();
    char *w = list->picked;
    if (*w < 0x7f) meaning->putText_ool(lookUpEnglish(dictionary, meaning, w, 0));
    else meaning->putText_ool(dictionary->translateWord(meaning, w, 0));
    meaning->draw();
    if (gesture == 0) strcpy(word, dictionary->key);
    *list->picked = 0;
  }
}

// the place in a text remembered (places[0].pos: the entry written last)
inline void rememberPlace(char *name, int pos)
{
  bool found = false;
  for (int i = 1; i < 20; i++)
    if (!strcmp(settings.places[i].name, name)) { found = true; settings.places[i].pos = pos; }
  if (!found) {
    if (settings.places[0].pos < 0) settings.places[0].pos = 1;
    else if (settings.places[0].pos < 19) settings.places[0].pos++;
    else settings.places[0].pos = 1;
    strcpy(settings.places[settings.places[0].pos].name, name);
    settings.places[settings.places[0].pos].pos = pos;
  }
  saveSettings();
}
// the word classes in the text (N. VT. ..) get their colours
inline void Dictionary::colourTags(char *m, int length)
{
  u16 n = length;
  for (u16 k = 0; k < n; ) {
    u16 len = wordClassLength(m, k);
    if (len) {
      out->addStyle(k, k + len, fg, bg, true);
      k += len;
    } else k++;
  }
}
// a Thai word
inline char *lookUpThai(Dictionary *d, Label *l, char *s)
{
  d->out = l;
  clearStyles(&l->styles, &l->styleTo);
  *d->text = 0;
  d->found = false;
  if (d->thaiIndex) {
    strncpy(d->key, s, 0x80);
    int res = d->longestWord(d->key, d->index[1], d->names[1], 0x7E6C, "");
    if (res >= 0) {
      d->readMeaning_ool(&d->entry, d->thai, d->thaiSize);
      d->found = true;
    } else strncpy(d->text, "meaning not found", d->cap);
  } else appendText_ool(d->text, d->cap, "lexitron not installed\n");
  char *m = d->text;
  d->colourTags(m, strlen(m));
  return m;
}
// the word found, with a "~" before it if it is not the one asked for
inline char *wordTitle(Dictionary *d)
{
  if (d->exact) {
    d->line[0] = 0;
    appendText_ool(d->line, 0x100, d->key);
  }
  else {
    d->line[0] = '~';
    d->line[1] = 0;
    appendText_ool(d->line, 0x100, d->key);
  }
  return d->line;
}
// looks up the text selected in the reader
inline void ReaderPage::lookUpSelection(Label *q, int keepPlace)
{
  if (*q->text && (gesture == 4 || gesture == 5)) {
    title->putText_ool(q->text);
    strncpy(selected, q->text, 0x200);
    title->draw();
  }
  if (*q->textCopy || *q->line) {
    if (*q->line) strcpy(lineWord, q->line);
    if (*q->textCopy) {
      strcpy(word1, q->textCopy);
      strcpy(word2, q->copy1);
      strcpy(word3, q->copy2);
    }
    if (keepPlace) rememberPlace(browser->fileName, q->place());
    char *w;
    if (*q->line) w = lineWord;
    else w = word1;
    title->putText_ool(w);
    title->draw();
    if (strcmp(lastWord, w) || !dictionary->exact) {
      strncpy(lastWord, w, 0x80);
      if (*w < 0x7f) {
        if (*q->text) {
          meaning->putText_ool(lookUpEnglish(dictionary, meaning, selected, 0));
          if (!dictionary->found) meaning->putText_ool(lookUpEnglish(dictionary, meaning, selected, 1));
        }
        else {
          meaning->putText_ool(lookUpEnglish(dictionary, meaning, w, 0));
          if (!dictionary->found) meaning->putText_ool(lookUpEnglish(dictionary, meaning, q->stem, 1));
        }
      }
      else {
        if (*q->text) meaning->putText_ool(dictionary->translateWord(meaning, w, 0));
        else meaning->putText_ool(lookUpThai(dictionary, meaning, w));
      }
      meaning->draw();
    }
    title->putText_ool(wordTitle(dictionary));
    title->draw();
    if (dictionary->found && gesture == 0) {
      phrases->words->addWord(dictionary->key);
      memcpy(&settings.phrases, phrases->words->store, sizeof(StringStore));
    }
    if (*q->textCopy) strcpy(word, dictionary->key);
    *q->textCopy = 0;
    *q->line = 0;
  }
}

// shows a word list in its label
inline void WordList::showWordList()
{
  putText_ool(words->join());
  if (styled) {
    short n = textLen;
    styles->clear();
    styleTo = -1;
    short i = 0;
    bool on = false;
    short start = 0;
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
  if (visible) {
    eraseBox();
    drawText();
    drawBox();
    if (hasScrollBar) scrollBar->draw();
  }
}

// an English word into the label l: its style ranges are filled by the lookup
inline char *Dictionary::englishInto(Label *l, char *s)
{
  out = l;
  l->styles->clear();
  l->styleTo = -1;
  return translateEnglish(s, 0);
}
inline void Dictionary::previousDictionary() { if (mode > 0) mode--; else mode = 3; }
inline void Dictionary::nextDictionary() { if (mode < 3) mode++; else mode = 0; }
// yes or no under the pen
__attribute__((noclone)) inline bool touched(AskBox *q) { return q->visible && gesture != -1; }
inline void AskBox::takeTouch()
{
  if (touched(this)) {
    if ((tileY == by1 - 1 || tileY == by1) && tileX <= bx1 && tileX >= bx1 - 5) { answer = 0; lastAnswer = 0; }
    else if ((tileY == by1 - 1 || tileY == by1) && tileX < bx1 - 6 && tileX >= bx1 - 10) { answer = 1; lastAnswer = 1; }
    gesture = -1;
  }
}
inline void AskBox::askFileName(char *s) { name[0] = 0; appendText_ool(name, 0x80, s); }
// the file browser's input: a directory opened, a file asked for
inline bool live(FileBrowser *q) { return q->visible && gesture != -1; }
inline void FileBrowser::browseTo(char *open, char *q)
{
  if (live(this)) {
  directoryList->handleTouch();
  if (*directoryList->picked) {
    if (!strcmp(directoryList->picked, "..")) {
      splitPath_ool(this);
      wentUp = true;
    }
    else {
      appendText_ool(directory, 0x100, directoryList->picked);
      appendText_ool(directory, 0x100, "/");
    }
    *directoryList->picked = 0;
    listDirectory();
    strncpy(settings.dir, directory, 0x80);
    if (wentUp) {
      Label *l = directoryList;
      char *s = l->buf;
      l->textStart = strstr(s, lastDirectory) - s - 2;
      if (l->textStart < 0) l->textStart = 0;
      else if ((u32)l->textStart > strlen(s)) l->textStart = strlen(s);
      wentUp = false;
    }
    redraw();
    ask->visible = false;
  }
  if (!ask->visible) {
    fileList->handleTouch();
    strcpy(fileName, fileList->picked);
    if (*fileName) {
      *fileList->picked = 0;
      strncpy(question, open, 0x100);
      appendText_ool(question, 0x100, fileName);
      appendText_ool(question, 0x100, q);
      touchHeld = false;
      *path = 0;
      ask->setText(question);
      ask->show();
      ask->askFileName(fileName);
    }
  }
  ask->takeTouch();
  if (ask->answer == 1) {
    strncpy(path, directory, 0x100);
    strncpy(settings.file, ask->name, 0x100);
    appendText_ool(path, 0x100, ask->name);
    strncpy(fileName, ask->name, 0x100);
  }
  if (ask->answer != -1) {
    ask->close();
    gesture = -1;
    redraw();
  }
  }
}
// the words of the selection looked up, if they are not the last ones
inline void pickedLine(ReaderPage *p)
{
  if (strcmp(p->lastWord, p->word)) {
    strncpy(p->lastWord, p->word, 0x80);
    p->meaning->putText_ool(dictionary->englishInto(p->meaning, p->word));
    p->meaning->draw();
    if (dictionary->found) {
      p->phrases->words->addWord(dictionary->key);
      memcpy(&settings.phrases, p->phrases->words->store, sizeof(StringStore));
    }
  }
  p->title->putText_ool(dictionary->key);
  p->title->draw();
}
// the browser and what it asked for: the text opened, the messages shown
// what the browser says: an error, or the directory's name
inline char *listText(FileBrowser *b) { if (b->dir) return b->message; return b->error; }
// the reader page's input
inline void ReaderPage::handlePage()
{
  if (!visible) return;

  browser->browseTo("open ", " ?");
  if (*browser->path) {
    browser->setVisible_ool(false);
    view->openText(browser->path, placeOf(browser->fileName));
    *browser->path = 0;
    if (openAtStart) {
      openAtStart = false;
      fileName->putText_ool(settings.file);
    }
    else fileName->putText_ool(browser->fileName);
    fileName->draw();
    view->show(true);
  }
  if (*listText(browser)) {
    fileName->putText_ool(listText(browser));
    fileName->draw();
    browser->clear();
  }
  if (menu->visible) menu->tapIcons();
  icon = menu->take();
  if (icon == 0) owner->goHome();
  else if (icon == 1) {
    for (int i = 0; i < 2; i++) full[i] = false;
    passedText->hide();
    phrases->hide();
    words->hide();
    passedTitle->hide();
    if (!showsDictionary && !showsHistory) {
      hideTextView_ool(view);
      view->isOpen = false;
      browser->setVisible_ool(true);
    }
    else {
      showsDictionary = false;
      showsHistory = false;
      if (view->isOpen) {
        view->show(true);
        view->redraw();
      }
      else {
        browser->setVisible_ool(true);
        browser->redraw();
      }
    }
  }
  else if (icon == 2) {
    strncpy(word, word1, 0x80);
    appendText_ool(word, 0x80, " ");
    appendText_ool(word, 0x80, word2);
    pickedLine(this);
  }
  else if (icon == 3) {
    strncpy(word, word1, 0x80);
    appendText_ool(word, 0x80, " ");
    appendText_ool(word, 0x80, word3);
    pickedLine(this);
  }
  else if (icon == 4) {
    strncpy(word, word1, 0x80);
    appendText_ool(word, 0x80, " ");
    appendText_ool(word, 0x80, word2);
    appendText_ool(word, 0x80, " ");
    appendText_ool(word, 0x80, word3);
    pickedLine(this);
  }
  else if (icon == 5) {
    if (showsDictionary) owner->openPage(0x15);
    else {
      if (*selected) dictionary->splitText(selected, true);
      else dictionary->splitText(word1, true);
      owner->openPage(2);
    }
  }
  else if (icon == 6) {
    showsHistory = true;
    hideTextView_ool(view);
    browser->setVisible_ool(false);
    passedText->hide();
    passedTitle->show_ool();
    passedTitle->putText_ool("eTXT            eDIC");
    passedTitle->draw();
    phrases->show_ool();
    phrases->showWordList();
    memcpy(words->words->store, &settings.words, sizeof(StringStore));
    words->show_ool();
    words->showWordList();
  }

  if (wordBar->visible) wordBar->tapIcons();
  icon = wordBar->take();
  if (icon == 0) playWord(voice, dictionary->key);
  else if (icon == 1) {
    dictionary->previousDictionary();
    settings.dictMode = dictionary->mode;
    if (*word1 < 0x7f) meaning->putText_ool(dictionary->englishInto(meaning, title->buf));
    meaning->draw();
  }
  else if (icon == 2) {
    dictionary->nextDictionary();
    settings.dictMode = dictionary->mode;
    if (*word1 < 0x7f) meaning->putText_ool(dictionary->englishInto(meaning, title->buf));
    meaning->draw();
  }
  else if (icon == 3) meaning->scrollBack();
  else if (icon == 4) meaning->scrollOn();

  if (readBar->visible) readBar->tapIcons();
  icon = readBar->take();
  if (icon == 0) {
    meaning->putText_ool("");
    meaning->draw();
    title->putText_ool("starting voice ...");
    title->draw();
    if (showsDictionary) passedText->readWordsAloud(title);
    else view->readWordsAloud(title);
    title->putText_ool("stop ...");
    title->draw();
  }
  else if (icon == 1) {
    meaning->putText_ool("");
    meaning->draw();
    title->putText_ool("starting voice ...");
    title->draw();
    if (showsDictionary) passedText->readAloud(title);
    else view->readAloud(title);
    title->putText_ool("stop ...");
    title->draw();
  }

  phrases->handleTouch();
  showMeaning(phrases);
  words->handleTouch();
  showMeaning(words);
  view->longPressed();
  lookUpSelection(view, 1);
  passedText->longPressed();
  lookUpSelection(passedText, 0);
}

inline char *Dictionary::thaiInto(Label *l, char *s)
{
  return translateWord(l, s, 0);
}
// the translation of a picked word: Thai or English by its first letter
inline void KeyPad::clearField()
{
  if (field) {
    field->putText_ool("");
    field->insertChar(last);
  }
}
inline char *Dictionary::wordsLike(char *s)
{
  *joined = 0;
  list->clear();
  if (mode == 0 || mode == 1) if (lexitronIndex) listWords(s, index[0], names[0], 0xCF13);
  if (mode == 0 || mode == 2) if (wordnetIndex) listWords(s, index[3], names[3], 0x2481F);
  if (mode == 0 || mode == 3) if (cideIndex) listWords(s, index[2], names[2], 0x2A88E);
  strncpy(joined, list->store->text, cap);
  return joined;
}
inline bool Dictionary::addListed(int pos, char *buf)
{
  parseEntry(pos, buf);
  if (strlen(joined) + strlen(entry.word) + 1 >= cap) return false;
  appendText_ool(joined, cap, entry.word);
  appendText_ool(joined, cap, "\n");
  return true;
}
inline void Dictionary::listFrom(char *key, int *index, char *buf, int count, int j)
{
  readEntry(index[j], strlen(key), buf);
  bool room = true;
  while (__builtin_strcasecmp(entry.word, key) == 0 && j <= count && room) {
    room = addListed(index[j], buf);
    readEntry(index[j], strlen(key), buf);
    j++;
  }
}
inline int Dictionary::searchListed(char *key, int *index, char *buf, int count)
{
  u16 len = strlen(key);
  int lo = 0, hi = count, mid, res = -1;
  do {
    mid = (lo + hi) / 2;
    readEntry(index[mid], len, buf);
    int r = __builtin_strcasecmp(entry.word, key);
    if (r < 0) lo = mid + 1;
    else if (r > 0) hi = mid - 1;
    else { res = mid; continue; }
    if ((lo > hi || (mid == hi && mid == lo)) && mid != -1) res = -2;
  } while (res == -1);
  return res;
}
inline void Dictionary::findListed(char *key, int *index, char *buf, int count)
{
  int pos = searchListed(key, index, buf, count);
  if (pos < 0) return;
  strncpy(this->key, entry.word, 0x80);
  listFrom(key, index, buf, count, firstEntry(key, index, buf, pos));
}
inline char *Dictionary::thaiWordsLike(char *s)
{
  *joined = 0;
  if (thaiIndex) findListed(s, index[1], names[1], 0x7E6C);
  return joined;
}
inline bool DictionaryPage::enterWord() { return key == 2 && *input->buf; }
// the dictionary page's input
inline void DictionaryPage::handlePage()
{
  if (!visible) return;

  history->handleTouch();
  if (*history->picked) {
    input->putText_ool(history->picked);
    input->draw();
    if (*history->picked < 0x7f) meaning->putText_ool(dictionary->englishInto(meaning, history->picked));
    else meaning->putText_ool(dictionary->thaiInto(meaning, history->picked));
    meaning->draw();
    if (gesture == 0) strncpy(lastPicked, history->picked, 0x100);
    *history->picked = 0;
  }

  matches->handleTouch();
  if (*matches->picked) {
    if (gesture == 0) strncpy(lastPicked, matches->picked, 0x100);
    if (strcmp(matches->picked, lastWord)) {
      strncpy(lastWord, matches->picked, 0x100);
      input->putText_ool(matches->picked);
      input->draw();
      if (*matches->picked < 0x7f) meaning->putText_ool(dictionary->englishInto(meaning, matches->picked));
      else meaning->putText_ool(dictionary->thaiInto(meaning, matches->picked));
      meaning->draw();
      *matches->picked = 0;
    }
  }

  if (menu->visible) menu->tapIcons();
  icon = menu->take();
  if (icon == 0) owner->goHome();
  else if (icon == 1) meaning->scrollBack();
  else if (icon == 2) meaning->scrollOn();

  if (upperBar->visible) upperBar->tapIcons();
  icon = upperBar->take();
  if (icon == 0) {
    dictionary->previousDictionary();
    settings.dictMode = dictionary->mode;
    if (!keys->page2) {
      meaning->putText_ool(dictionary->englishInto(meaning, input->buf));
      meaning->draw();
    }
  }
  else if (icon == 1) {
    dictionary->nextDictionary();
    settings.dictMode = dictionary->mode;
    if (!keys->page2) {
      meaning->putText_ool(dictionary->englishInto(meaning, input->buf));
      meaning->draw();
    }
  }
  else if (icon == 2) meaning->scrollBack();

  if (lowerBar->visible) lowerBar->tapIcons();
  icon = lowerBar->take();
  if (icon == 0) {
    if (passText) owner->openPage(11);
    else owner->openPage(1);
  }
  else if (icon == 1) playWord(voice, dictionary->key);
  else if (icon == 2) meaning->scrollOn();

  keys->handleKeys();
  key = keys->take();
  if (enterWord()) {
    strncpy(lastWord, input->buf, 0x100);
    if (*(u8 *)&keys->page2 == 0) meaning->putText_ool(dictionary->englishInto(meaning, input->buf));
      else if (*(u8 *)&keys->page2 == 1) meaning->putText_ool(dictionary->thaiInto(meaning, input->buf));
      if (dictionary->found) {
        startAnew = true;
        history->words->addWord(dictionary->key);
        memcpy(&settings.words, history->words->store, sizeof(StringStore));
        history->showWordList();
      }
      meaning->draw();
  }
  else if (key > 0x20 || key == 6 || key == 0) {
    if (startAnew) {
      keys->clearField();
      startAnew = false;
    }
    if (*(u8 *)&keys->page2 == 0) {
      matches->putText_ool(dictionary->wordsLike(input->buf));
      matches->colourLines();
    }
    else if (*(u8 *)&keys->page2 == 1) {
      matches->putText_ool(dictionary->thaiWordsLike(input->buf));
      matches->colourLines();
    }
  }
  input->longPressed();
}

