#include "dictionary_page.h"
#include <string.h>
#include "dictionary.h"
#include "gfx.h"
#include "input.h"
#include "main_screen.h"
#include "text.h"
#include "voice.h"

DictionaryPage::DictionaryPage(u8 x0, u8 x1, u8 y0, u8 y1, MainScreen *owner) : Widget(x0, x1, y0, y1), owner(owner)
{
  menu = new IconBar(0, 3, 0, 1);
  menu->frameColor = White;
  menu->add(homeBitmap);

  upperBar = new IconBar(20, 31, 0, 0, 16);
  upperBar->frameColor = White;
  upperBar->add(wordBackBitmap);
  upperBar->add(wordForwardBitmap);
  upperBar->add(lineUpBitmap);

  lowerBar = new IconBar(20, 31, 1, 1, 16);
  lowerBar->frameColor = White;
  lowerBar->add(eTextBitmap);
  lowerBar->add(speakerBitmap);
  lowerBar->add(lineDownBitmap);

  input = new Label(4, 19, 0, 1);
  input->yOff = 8;
  input->tx0++;
  input->ty1--;
  input->fromOrigin = true;
  input->setColors(Black, FieldColor);
  input->addSelection();
  input->setEditable();

  history = new WordList(0, 15, 2, 6);
  history->words.newestFirst = true;
  history->words.moveUp = true;
  history->words.store = settings.words;
  matches = new WordList(16, 31, 2, 6);
  keys = new KeyPad(0, 31, 7, 11, input);

  meaning = new Label(0, 31, 0, 11);
  meaning->useTopScreen();
}

void DictionaryPage::show()
{
  visible = true;
  input->show();
  meaning->show();
  history->show();
  history->refill();
  matches->show();
  matches->colorLines();
  keys->show();
  menu->show();
  upperBar->show();
  lowerBar->show();
}

void DictionaryPage::hide()
{
  visible = false;
  input->hide();
  meaning->hide();
  keys->hide();
  history->hide();
  matches->hide();
  menu->hide();
  upperBar->hide();
  lowerBar->hide();
}

void DictionaryPage::showWords(const char *words)
{
  passesText = false;
  matches->putText(words);
  input->putText("");
  meaning->putText("");
}

void DictionaryPage::lookUp(const char *word)
{
  input->putText(word);
  input->draw();
  meaning->putText(dictionary->translate(meaning, word));
  meaning->draw();
}

void DictionaryPage::lookUpInput()
{
  copyString(lastWord, 0x80, input->buf);
  if (keys->isThai()) meaning->putText(dictionary->translateThai(meaning, input->buf));
  else meaning->putText(dictionary->translateEnglish(meaning, input->buf));
  if (dictionary->found) {
    startAnew = true;
    history->words.add(dictionary->key);
    settings.words = history->words.store;
    history->refill();
  }
  meaning->draw();
}

void DictionaryPage::changeMode()
{
  settings.dictMode = dictionary->mode;
  if (keys->isThai()) return;
  meaning->putText(dictionary->translateEnglish(meaning, input->buf));
  meaning->draw();
}

void DictionaryPage::handleKeys()
{
  keys->handlePen();
  int key = keys->takeKey();
  if (key == KeyPad::Enter) {
    if (*input->buf) lookUpInput();
  }
  else if (key > ' ' || key == KeyPad::Backspace || key == KeyPad::Delete) {
    if (startAnew) keys->startField();
    startAnew = false;
    matches->putText(dictionary->listWords(input->buf, keys->isThai()));
    matches->colorLines();
  }
}

void DictionaryPage::handlePen()
{
  if (!visible) return;

  history->handlePen();
  if (*history->picked) {
    lookUp(history->picked);
    *history->picked = 0;
  }
  matches->handlePen();
  if (*matches->picked) {
    if (strcmp(matches->picked, lastWord) != 0) {
      strcpy(lastWord, matches->picked);
      lookUp(lastWord);
    }
    *matches->picked = 0;
  }

  if (menu->tappedIcon() == 0) owner->showStartPage();

  switch (upperBar->tappedIcon()) {
  case 0:
    dictionary->previousMode();
    changeMode();
    break;
  case 1:
    dictionary->nextMode();
    changeMode();
    break;
  case 2:
    meaning->scrollBack();
    break;
  }

  switch (lowerBar->tappedIcon()) {
  case 0:
    if (passesText) owner->readMeaning(meaning->buf, input->buf);
    else owner->showReader();
    break;
  case 1:
    playWord(dictionary->key);
    break;
  case 2:
    meaning->scrollOn();
    break;
  }

  handleKeys();
  input->handlePen();
}
