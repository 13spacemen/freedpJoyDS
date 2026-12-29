#include "globals.h"
#include "gfx.h"
#include "data.h"
#include "functions.h"
#include "widget.h"
#include "dictionary.h"
#include "controls.h"
#include "network.h"
#include "recorder.h"
#include "joypad.h"
#include "main_screen.h"

#include "drawing.inl"
#include "touch.inl"
#include "label_show.inl"
#include "widget.inl"
#include "widget_scroll.inl"
#include "dictionary.inl"
#include "speech.inl"
#include "label.inl"
#include "text_view.inl"
#include "icon_bar.inl"
#include "keyboard.inl"
#include "network.inl"
#include "joypad.inl"
#include "reader.inl"
#include "main_screen.inl"
#include "translate.inl"
#include "pages_input.inl"
#include "pages.inl"

// Asks `visible` itself and keeps "the pen is on a tile" in a flag: the bounds then count as run behind the join, more often than the load of tileX. Not `hit = tileHit()`.
inline void PageIcons::tick()
{
  bool hit = false;
  if (visible) {
    locatePen(*this, fromOrigin);
    if (tileHit()) hit = true;
  }
  if (hit && tileX >= tx0 && tileX <= tx1 && tileY >= ty0 && tileY <= ty1) if (gesture == 0) {
    int x = (u16)tileX;
    if (x >= 3 && x <= 10) icon = 0;
    else if (x >= 12 && x <= 19) icon = 1;
    else if (x >= 21 && x <= 28) icon = 2;
  }
}
inline void MainScreen::showTapped()
{
  if (tapped == 0) { joypadPage->hide(); readerPage->setVisible(1); }
  else if (tapped == 1) { joypadPage->hide(); dictionaryPage->showPage(); }
  else if (tapped == 2) joypadPage->setJoypadVisible(1);
}
inline void MainScreen::tick()
{
  [&]{
  if (visible) {
    if (bar->visible) bar->tapIcons();
    tapped = bar->take();
    if (tapped == 0) {
      log->putText_ool("\nmy life...\npa and thong, tee, aae, minksri\n\ndon't forget the time.\nRang Hill in Phuket, Thailand.\n\n \315\302\350\322\305\327\301\340\307\305\322(\340\242\322\303\321\247 \300\331\340\241\347\265 \273\303\320\340\267\310\344\267\302)");
      log->draw();
    }
    else if (tapped == 1) ;
    else if (tapped == 2) ;
    else if (tapped == 3) ;
    else if (tapped == 4) {
      FileBrowser *w = readerPage->browser;
      w->directory[0] = '/';
      w->directory[1] = 0;
      w->listDirectory();
      strncpy(settings.dir, w->directory, 0x80);
      readerPage->phrases->words->clear();
      readerPage->words->words->clear();
      dictionaryPage->history->words->clear();
      settings.dir[0] = '/';
      settings.dir[1] = 0;
      settings.file[0] = 0;
      settings.dictMode = 0;
      settings.unusedMode = 0;
      settings.phrases.clear();
      settings.words.clear();
      saveSettings();
      showStartPage();
    }
    else if (tapped == 6) {
      saveSettings();
      finished = true;
    }
    readerPage->handlePage();
    dictionaryPage->handlePage();
    about->longPressed();
    icons->tick();
    tapped = icons->take();
    if (tapped == 0) {
      hideTop();
      dictionaryPage->hide();
      bar->hide();
      readerPage->showsDictionary = false;
      readerPage->setVisible(1);
      page = 1;
    }
    else if (tapped == 1) {
      showDictionary();
      dictionaryPage->passText = true;
      page = 2;
    }
    else if (tapped == 2) {
      hideTop();
      dictionaryPage->hide();
      bar->hide();
      readerPage->showsDictionary = false;
      readerPage->hide();
      page = 3;
    }
    joypadPage->handleJoypad();
    showTapped();
  }
  }();
  showTapped();
}
int main(void)
{
  fatInitDefault();
  consoleDemoInit();
  lcdMainOnBottom();
  cursor.x0 = 0;
  cursor.y0 = 0;
  cursor.w = 0x100;
  cursor.h = 0x180;
  topScreen.px = BG_BMP_RAM_SUB(0);
  topScreen1.px = BG_BMP_RAM_SUB(6);
  bottomScreen[0].px = BG_BMP_RAM(0);
  bottomScreen[1].px = BG_BMP_RAM(6);
  bottomScreen[2].px = BG_BMP_RAM(24);
  REG_DISPCNT = MODE_5_2D | DISPLAY_BG2_ACTIVE | DISPLAY_BG3_ACTIVE;
  VRAM_A_CR = VRAM_ENABLE | VRAM_A_MAIN_BG;
  VRAM_B_CR = VRAM_ENABLE | VRAM_B_MAIN_BG_0x06020000;
  REG_BG3CNT = BG_BMP16_256x256 | BG_PRIORITY(3);
  REG_BG3PA = 0x100;
  REG_BG3PB = 0;
  REG_BG3PC = 0;
  REG_BG3PD = 0x100;
  REG_BG3X = 0;
  REG_BG3Y = 0;
  REG_DISPCNT_SUB = MODE_3_2D | DISPLAY_BG3_ACTIVE;
  VRAM_C_CR = VRAM_ENABLE | VRAM_C_SUB_BG;
  BACKGROUND_SUB.control[3] = BG_BMP16_256x256;
  BACKGROUND_SUB.bg3_rotation.hdy = 0;
  BACKGROUND_SUB.bg3_rotation.hdx = 0x100;
  BACKGROUND_SUB.bg3_rotation.vdx = 0;
  BACKGROUND_SUB.bg3_rotation.vdy = 0x100;
  dictionary = new DsDictionary;
  dictionary->openAll();
  App screen;
  screen.title->putText_ool("        edpJoy 0.7.1\n      edicpop.blogspot.com");
  screen.about->putText_ool("edpJoy\n- this program is used to control computer by edpJoyWIN, DEB, MAC, ANDROID\n0.7.1\n2561/01/25\n - can choose one(1-4) or all servers.\n0.7.0\n2560/08/30\n0.6.2\n - change level response(1-5).\n0.6.1\n2559/08/30\n - change mouse mode and START+UDLF, SELECT+UDLR.\n0.6.0\n2559/03/14\n - add mouse mode(PC) and extend keys(1,2,...,-,=).\n0.5.5\n2558/11/06\n - can use UP,DOWN,LEFT,RIGHT instead circlepad.\n - can use Y,X,B,A instead cstick.\n - cpad can reset by R1.\n - cstick can left rotate.\n0.4.2\n2558/04/06\n0.4.1\n2558/03/13\n0.3\n2558/02/27\nstart\n2558/02/18\n\nedicpop\n- This program helps to find the meaning of words.Apk no words attached. Need to be loaded from https://www.dropbox.com/sh/y67mm1ehvxo3zwm/H_GPtW7_a3 (can open the link in menu of the phone).\n- keep history of the words.\n- can adjust the screen size 3 levels (x1, x1.5 ,x2).\n- can pronounce words\n   - english from mp3 files (lexitron) download and google Text To Speech.\n   - thai from mp3 files (lexitron). download\n\neTXT - The program reads a text file format ascii file (English or Thailand), then touch on it to show the meaning.\n - can mix words from the current word.\n - can mark the desired text (with touch hold and drag). And this text can be sent to edic search word with all.\n - can get text from clipboard (windows, android).\n - use google text-to-speech pronounce the words which is determined the sentence by space.\n - use mp3 files pronounce the words which is determined the sentence by the available mp3 files.\n\neDIC - Dictionary program.\n - has own keyboard.\n - can find the next word.\n - meaning (message) can be sent to etxt finding the meaning again.\n\ninstalling\nWORDS\n- install edicpopAND.apk\n- create folder /mnt/sdcard/edicpop or /sdcard/edicpop\n- copy files to this folder(get link from my web)\n (eng-thai) lexitron-et-2.0.idx,lexitron-et-2.0.dict\n (thai-eng) lexitron-te-2.0.idx,lexitron-te-2.0.dict\n (wordnet) dictd_www.dict.org_wn.idx,dictd_www.dict.org_wn.dict.dz\n (cide) dictd_www.dict.org_gcide.idx,dictd_www.dict.org_gcide.dict.dz\nthank STARDICT by huzheng\n\nPRONOUNCES\n- create folder /mnt/sdcard/edicpop or /sdcard/edicpop\n- copy LexThaiMP3.dat LexThaiMP3.idx LexEnglishMP3.dat LexEnglishMP3.idx to this folder.\n******************************\nto mae PA and pa TONG\nby KEE...\n******************************");
  screen.showStartPage();
  powerControl = REG_POWERCNT;
  while (!finished) {
    readGesture();
    anyInput();
    if (gesture == 0) {
      if (untouchedTicks > 30) {
        powerOn(POWER_ALL);
        gesture = -1;
      }
      untouchedTicks = 0;
    }
    screen.tick();
    swiWaitForVBlank();
    if (++frames > 120) {
      frames = 0;
      if (untouchedTicks < 128) untouchedTicks++;
      if (idleTicks < 128) idleTicks++;
      if (untouchedTicks > 30) powerOff(POWER_LCD);
      if (untouchedTicks >= 30 && idleTicks >= 60) {
        saveSettings();
        powerOff(POWER_ALL);
        gesture = -1;
        frames = 0;
        idleTicks = 0;
        while (gesture) {
          readGesture();
          swiWaitForVBlank();
          if (++frames == 60) {
            frames = 0;
            idleTicks++;
          }
          if (idleTicks == 240) powerOn(PM_SYSTEM_PWR);
        }
        powerOn(POWER_ALL);
      }
    }
    if (touchHeld) heldFrames++;
    gesture = -1;
  }
  return 0;
}

// an out-of-line insert, also where the compiler would rather copy it in
template StyleList::iterator StyleList::insert(StyleList::iterator, const Style &);
