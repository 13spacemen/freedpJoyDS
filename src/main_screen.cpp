#include "main_screen.h"
#include <string.h>
#include <sys/stat.h>
#include "dictionary.h"
#include "gfx.h"
#include "input.h"

static const char aboutText[] =
  "edpJoy\n"
  "- this program is used to control computer by edpJoyWIN, DEB, MAC, ANDROID\n"
  "0.7.1\n"
  "2561/01/25\n"
  " - can choose one(1-4) or all servers.\n"
  "0.7.0\n"
  "2560/08/30\n"
  "0.6.2\n"
  " - change level response(1-5).\n"
  "0.6.1\n"
  "2559/08/30\n"
  " - change mouse mode and START+UDLF, SELECT+UDLR.\n"
  "0.6.0\n"
  "2559/03/14\n"
  " - add mouse mode(PC) and extend keys(1,2,...,-,=).\n"
  "0.5.5\n"
  "2558/11/06\n"
  " - can use UP,DOWN,LEFT,RIGHT instead circlepad.\n"
  " - can use Y,X,B,A instead cstick.\n"
  " - cpad can reset by R1.\n"
  " - cstick can left rotate.\n"
  "0.4.2\n"
  "2558/04/06\n"
  "0.4.1\n"
  "2558/03/13\n"
  "0.3\n"
  "2558/02/27\n"
  "start\n"
  "2558/02/18\n"
  "\n"
  "edicpop\n"
  "- This program helps to find the meaning of words.Apk no words attached. Need to be loaded from "
  "https://www.dropbox.com/sh/y67mm1ehvxo3zwm/H_GPtW7_a3 (can open the link in menu of the phone).\n"
  "- keep history of the words.\n"
  "- can adjust the screen size 3 levels (x1, x1.5 ,x2).\n"
  "- can pronounce words\n"
  "   - english from mp3 files (lexitron) download and google Text To Speech.\n"
  "   - thai from mp3 files (lexitron). download\n"
  "\n"
  "eTXT - The program reads a text file format ascii file (English or Thailand), then touch on it to show the "
  "meaning.\n"
  " - can mix words from the current word.\n"
  " - can mark the desired text (with touch hold and drag). And this text can be sent to edic search word with all.\n"
  " - can get text from clipboard (windows, android).\n"
  " - use google text-to-speech pronounce the words which is determined the sentence by space.\n"
  " - use mp3 files pronounce the words which is determined the sentence by the available mp3 files.\n"
  "\n"
  "eDIC - Dictionary program.\n"
  " - has own keyboard.\n"
  " - can find the next word.\n"
  " - meaning (message) can be sent to etxt finding the meaning again.\n"
  "\n"
  "installing\n"
  "WORDS\n"
  "- install edicpopAND.apk\n"
  "- create folder /mnt/sdcard/edicpop or /sdcard/edicpop\n"
  "- copy files to this folder(get link from my web)\n"
  " (eng-thai) lexitron-et-2.0.idx,lexitron-et-2.0.dict\n"
  " (thai-eng) lexitron-te-2.0.idx,lexitron-te-2.0.dict\n"
  " (wordnet) dictd_www.dict.org_wn.idx,dictd_www.dict.org_wn.dict.dz\n"
  " (cide) dictd_www.dict.org_gcide.idx,dictd_www.dict.org_gcide.dict.dz\n"
  "thank STARDICT by huzheng\n"
  "\n"
  "PRONOUNCES\n"
  "- create folder /mnt/sdcard/edicpop or /sdcard/edicpop\n"
  "- copy LexThaiMP3.dat LexThaiMP3.idx LexEnglishMP3.dat LexEnglishMP3.idx to this folder.\n"
  "******************************\n"
  "to mae PA and pa TONG\n"
  "by KEE...\n"
  "******************************";

static const char dedication[] =
  "\n"
  "my life...\n"
  "pa and thong, tee, aae, minksri\n"
  "\n"
  "don't forget the time.\n"
  "Rang Hill in Phuket, Thailand.\n"
  "\n"
  " \315\302\350\322\305\327\301\340\307\305\322(\340\242\322\303\321\247 \300\331\340\241\347\265 "
  "\273\303\320\340\267\310\344\267\302)";

PageIcons::PageIcons(u8 x0, u8 x1, u8 y0, u8 y1) : Widget(x0, x1, y0, y1)
{
  color = Black;
  frameColor = White;
}

void PageIcons::show()
{
  visible = true;
  eraseBox();
  drawImage(pageTextBitmap, 24, ty0 * 16, 64, 64);
  drawImage(pageDictionaryBitmap, 96, ty0 * 16, 64, 64);
  drawImage(pageJoypadBitmap, 168, ty0 * 16, 64, 64);
  drawBox();
}

int PageIcons::tappedIcon()
{
  if (!visible || !penInside() || gesture != Tap) return None;
  if (tileX >= 3 && tileX <= 10) return Reader;
  if (tileX >= 12 && tileX <= 19) return Dictionary;
  if (tileX >= 21 && tileX <= 28) return Joypad;
  return None;
}

MainScreen::MainScreen() : Widget(0, 31, 0, 22)
{
  mkdir("/edicpop", 0770);
  loadSettings();
  dictionary->mode = settings.dictMode;

  color = Black;
  bar = new IconBar(4, 31, 0, 1);
  bar->frameColor = White;
  bar->add(aboutBitmap);
  bar->add(barsBitmap);
  bar->add(barsBitmap);
  bar->add(barsBitmap);
  bar->add(clearHistoryBitmap);
  bar->add(barsBitmap);
  bar->add(exitBitmap);

  title = new Label(0, 31, 2, 4);
  title->putText("        edpJoy 0.7.1\n      edicpop.blogspot.com");
  icons = new PageIcons(0, 31, 5, 8);
  about = new Label(0, 31, 9, 11);
  about->addScrollBar();
  about->putText(aboutText);
  log = new Label(0, 31, 0, 11);
  log->useTopScreen();
  log->putText(dictionary->log);

  readerPage = new ReaderPage(0, 31, 0, 11, this);
  dictionaryPage = new DictionaryPage(0, 31, 0, 11, this);
  joypadPage = new JoypadPage(0, 31, 0, 11, this);
}

void MainScreen::showStartPage()
{
  readerPage->hide();
  dictionaryPage->hide();
  joypadPage->hide();
  visible = true;
  eraseBox();
  title->show();
  log->show();
  about->show();
  icons->show();
  bar->show();
}

void MainScreen::hideStartPage()
{
  title->hide();
  about->hide();
  log->hide();
  icons->hide();
  bar->hide();
}

void MainScreen::showReader()
{
  gesture = NoGesture;
  hideStartPage();
  dictionaryPage->hide();
  readerPage->show();
}

void MainScreen::readMeaning(const char *meaning, const char *word)
{
  readerPage->passText(meaning, word);
  showReader();
}

void MainScreen::showDictionary()
{
  gesture = NoGesture;
  hideStartPage();
  readerPage->hide();
  dictionaryPage->show();
}

void MainScreen::showFoundWords()
{
  dictionaryPage->showWords(dictionary->list.store.text);
  showDictionary();
}

void MainScreen::clearHistory()
{
  readerPage->browser->openDirectory("/");
  readerPage->phrases->words.clear();
  dictionaryPage->history->words.clear();
  strcpy(settings.dir, "/");
  settings.file[0] = 0;
  settings.dictMode = Dictionary::All;
  settings.phrases.clear();
  settings.words.clear();
  saveSettings();
}

void MainScreen::tick()
{
  switch (bar->tappedIcon()) {
  case 0:
    log->putText(dedication);
    log->draw();
    break;
  case 4:
    clearHistory();
    showStartPage();
    break;
  case 6:
    saveSettings();
    finished = true;
    break;
  }

  readerPage->handlePen();
  dictionaryPage->handlePen();
  joypadPage->tick();
  about->handlePen();
  switch (icons->tappedIcon()) {
  case PageIcons::Reader:
    readerPage->showsPassedText = false;
    showReader();
    break;
  case PageIcons::Dictionary:
    dictionaryPage->passesText = true;
    showDictionary();
    break;
  case PageIcons::Joypad:
    hideStartPage();
    joypadPage->show();
    break;
  }
}
