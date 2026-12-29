
ROM_BODY inline void MainScreen::goHome() { showStartPage(); }

inline void App::goHome() { showStartPage(); }

// switches the top screen to another page
inline void ReaderPage::hide()
{
  visible = false;
  menu->hide(); wordBar->hide(); readBar->hide();
  hideTextView_ool(view);
  phrases->hide(); words->hide(); passedText->hide(); passedTitle->hide();
  meaning->hide(); title->hide(); fileName->hide();
  eraseBox();
}
// shows or hides the dictionary page
static inline void labelShow(Label *l, bool v) { if (v) l->show(); else l->hide(); }
inline void DictionaryPage::setVisible(bool v)
{
  visible = v;
  labelShow(input, v); labelShow(meaning, v);
  if (!keysHidden) keys->setVisible(v);
  labelShow(history, v); labelShow(matches, v);
  menu->setVisible(v); upperBar->setVisible(v); lowerBar->setVisible(v);
}
inline void DictionaryPage::hide() { setVisible(false); }
inline void MainScreen::hideTop()
{
  title->hide(); about->hide(); log->hide();
  icons->hide();
}
inline void MainScreen::fill(u8 p)
{
  if (p == 1) ;
  else if (p == 11) {
    readerPage->passedText->putText_ool(dictionaryPage->meaning->buf);
    readerPage->passedTitle->putText_ool(dictionaryPage->input->buf);
    readerPage->showsDictionary = true;
    readerPage->title->putText_ool("");
    readerPage->meaning->putText_ool("");
  }
  else if (p == 2) {
    dictionaryPage->passText = false;
    dictionaryPage->matches->putText_ool(dictionary->list->store->text);
    dictionaryPage->input->putText_ool("");
    dictionaryPage->meaning->putText_ool("");
  }
}
inline void MainScreen::showDictionary()
{
  hideTop();
  readerPage->hide();
  bar->hide();
  dictionaryPage->showPage();
}
inline void MainScreen::openPage(u8 p)
{

  gesture = -1;
  page = p;
  fill(p);
  if (page == 0) showStartPage();
  else if (page == 1 || page == 11) {
    hideTop();
    dictionaryPage->hide();
    bar->hide();
    readerPage->setVisible(1);
  }
  else if (page == 2 || page == 21) {
    showDictionary();
  }
}

inline void App::openPage(u8 p) { MainScreen::openPage(p); }

