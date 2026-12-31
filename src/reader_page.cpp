#include "reader_page.h"
#include <string.h>
#include "dictionary.h"
#include "gfx.h"
#include "input.h"
#include "main_screen.h"
#include "text.h"
#include "voice.h"

ReaderPage::ReaderPage(u8 x0, u8 x1, u8 y0, u8 y1, MainScreen *owner) : Widget(x0, x1, y0, y1), owner(owner)
{
  menu = new IconBar(0, 27, 0, 1);
  menu->frameColor = White;
  menu->add(homeBitmap);
  menu->add(folderBitmap);
  menu->add(split12Bitmap);
  menu->add(split13Bitmap);
  menu->add(split123Bitmap);
  menu->add(textToDictionaryBitmap);
  menu->add(historyBitmap);

  readBar = new IconBar(28, 31, 0, 1);
  readBar->frameColor = White;
  readBar->add(fileBitmap);

  wordBar = new IconBar(12, 31, 2, 2, 16);
  wordBar->frameColor = White;
  wordBar->add(speakerBitmap);
  wordBar->add(wordBackBitmap);
  wordBar->add(wordForwardBitmap);
  wordBar->add(lineUpBitmap);
  wordBar->add(lineDownBitmap);

  browser = new FileBrowser(0, 31, 3, 11);
  view = new TextView(0, 31, 3, 11);

  phrases = new WordList(0, 15, 4, 11);
  phrases->words.newestFirst = true;
  phrases->words.moveUp = true;
  phrases->words.store = settings.phrases;
  history = new WordList(16, 31, 4, 11);

  passedTitle = new Label(0, 31, 3, 3);
  passedTitle->setColors(Black, FieldColor);
  passedText = new Label(0, 31, 4, 11);
  passedText->addScrollBar();
  passedText->scrollBar->fades = true;
  passedText->addSelection();

  title = new Label(0, 31, 0, 0);
  title->useTopScreen();
  title->setColors(Black, FieldColor);
  meaning = new Label(0, 31, 1, 10);
  meaning->useTopScreen();
  fileName = new Label(0, 19, 11, 11);
  fileName->useTopScreen();
  fileName->setColors(Black, FieldColor);
}

void ReaderPage::show()
{
  visible = true;
  menu->show();
  wordBar->show();
  readBar->show();
  view->hide();
  phrases->hide();
  history->hide();
  passedText->hide();
  passedTitle->hide();
  meaning->show();
  title->show();
  fileName->show();

  if (showsPassedText) {
    browser->hide();
    passedText->show();
    passedTitle->show();
  }
  else {
    if (openLast && settings.file[0]) openLastText();
    showBrowserOrText();
  }
}

void ReaderPage::hide()
{
  menu->hide();
  wordBar->hide();
  readBar->hide();
  view->hide();
  phrases->hide();
  history->hide();
  passedText->hide();
  passedTitle->hide();
  meaning->hide();
  title->hide();
  fileName->hide();
  Widget::hide();
}

void ReaderPage::passText(const char *text, const char *name)
{
  passedText->putText(text);
  passedTitle->putText(name);
  showsPassedText = true;
  title->putText("");
  meaning->putText("");
}

void ReaderPage::showBrowserOrText()
{
  if (view->isOpen) view->show();
  else browser->show();
}

void ReaderPage::openLastText()
{
  openLast = false;
  *browser->message = 0;
  strcpy(browser->path, settings.dir);
  strcat(browser->path, settings.file);
  strcpy(browser->fileName, settings.file);
  view->open(browser->path, placeOf(browser->fileName));
}

void ReaderPage::openChosenText()
{
  browser->hide();
  view->open(browser->path, placeOf(browser->fileName));
  *browser->path = 0;
  fileName->putText(browser->fileName);
  fileName->draw();
  view->show();
}

void ReaderPage::showLists()
{
  showsHistory = true;
  view->hide();
  browser->hide();
  passedText->hide();
  passedTitle->putText("eTXT            eDIC");
  passedTitle->show();
  phrases->show();
  phrases->refill();
  history->words.store = settings.words;
  history->show();
  history->refill();
}

void ReaderPage::setTitle(const char *s)
{
  title->putText(s);
  title->draw();
}

void ReaderPage::lookUp(const char *word, bool longest)
{
  meaning->putText(dictionary->translate(meaning, word, longest));
}

void ReaderPage::rememberWord()
{
  phrases->words.add(dictionary->key);
  settings.phrases = phrases->words.store;
}

// The word tapped last together with one or both of the next two.
void ReaderPage::lookUpWords(const char *second, const char *third)
{
  char words[0x81];
  if (third) snprintf(words, sizeof words, "%s %s %s", word1, second, third);
  else snprintf(words, sizeof words, "%s %s", word1, second);
  if (strcmp(lastWord, words) != 0) {
    strcpy(lastWord, words);
    meaning->putText(dictionary->translateEnglish(meaning, words));
    meaning->draw();
    if (dictionary->found) rememberWord();
  }
  setTitle(dictionary->key);
}

void ReaderPage::lookUpPicked(WordList *list)
{
  if (!*list->picked) return;
  setTitle(list->picked);
  lookUp(list->picked);
  meaning->draw();
  *list->picked = 0;
}

// Looks up what was tapped or selected in a text.
void ReaderPage::lookUpSelection(Label *label)
{
  if (*label->selected && (gesture == LongPress || gesture == Hold)) {
    strcpy(selected, label->selected);
    setTitle(selected);
  }
  if (!*label->word) return;

  strcpy(word1, label->word);
  strcpy(word2, label->word2);
  strcpy(word3, label->word3);
  *label->word = 0;
  if (label == view) rememberPlace(browser->fileName, view->filePos);

  setTitle(word1);
  if (strcmp(lastWord, word1) != 0 || !dictionary->exact) {
    strcpy(lastWord, word1);
    if (startsThai(word1)) lookUp(word1, !*label->selected);
    else if (*label->selected) {
      lookUp(selected);
      if (!dictionary->found) lookUp(selected, true);
    }
    else {
      lookUp(word1);
      if (!dictionary->found) lookUp(label->rest, true);
    }
    meaning->draw();
  }

  char found[0x82];
  sprintf(found, "%s%s", dictionary->exact ? "" : "~", dictionary->key);
  setTitle(found);
  if (dictionary->found && gesture == Tap) rememberWord();
}

void ReaderPage::handlePen()
{
  if (!visible) return;

  browser->handlePen();
  if (*browser->path) openChosenText();
  if (*browser->message) {
    fileName->putText(browser->message);
    fileName->draw();
    *browser->message = 0;
  }

  handleMenu();
  handleWordBar();
  handleReadBar();

  phrases->handlePen();
  lookUpPicked(phrases);
  history->handlePen();
  lookUpPicked(history);
  view->handlePen();
  lookUpSelection(view);
  passedText->handlePen();
  lookUpSelection(passedText);
}

void ReaderPage::handleMenu()
{
  switch (menu->tappedIcon()) {
  case 0:
    owner->showStartPage();
    break;
  case 1:                    // the files; from the lists or the passed text back to the text
    passedText->hide();
    phrases->hide();
    history->hide();
    passedTitle->hide();
    if (!showsPassedText && !showsHistory) {
      view->hide();
      view->isOpen = false;
    }
    showsPassedText = false;
    showsHistory = false;
    showBrowserOrText();
    break;
  case 2:
    lookUpWords(word2);
    break;
  case 3:
    lookUpWords(word3);
    break;
  case 4:
    lookUpWords(word2, word3);
    break;
  case 5:
    if (showsPassedText) owner->showDictionary();
    else {
      dictionary->splitText(*selected ? selected : word1);
      owner->showFoundWords();
    }
    break;
  case 6:
    showLists();
    break;
  }
}

void ReaderPage::handleWordBar()
{
  int icon = wordBar->tappedIcon();
  switch (icon) {
  case 0:
    playWord(dictionary->key);
    break;
  case 1:
  case 2:
    if (icon == 1) dictionary->previousMode();
    else dictionary->nextMode();
    settings.dictMode = dictionary->mode;
    if (!startsThai(word1)) meaning->putText(dictionary->translateEnglish(meaning, title->buf));
    meaning->draw();
    break;
  case 3:
    meaning->scrollBack();
    break;
  case 4:
    meaning->scrollOn();
    break;
  }
}

void ReaderPage::handleReadBar()
{
  if (readBar->tappedIcon() != 0) return;
  meaning->putText("");
  meaning->draw();
  setTitle("starting voice ...");
  Label *text = showsPassedText ? passedText : view;
  text->readAloud(title);
  setTitle("stop ...");
}
