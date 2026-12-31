// edpJoy: a dictionary, a reader for texts and a joypad for a PC, on a Nintendo DS.
#include <fat.h>
#include <nds.h>
#include "dictionary.h"
#include "input.h"
#include "main_screen.h"
#include "settings.h"

// Both screens show a bitmap; the main one is below, on the touch screen.
static void setUpScreens()
{
  consoleDemoInit();
  lcdMainOnBottom();

  videoSetMode(MODE_5_2D | DISPLAY_BG2_ACTIVE | DISPLAY_BG3_ACTIVE);
  vramSetBankA(VRAM_A_MAIN_BG);
  vramSetBankB(VRAM_B_MAIN_BG_0x06020000);
  REG_BG3CNT = BG_BMP16_256x256 | BG_PRIORITY(3);
  REG_BG3PA = 0x100;
  REG_BG3PB = 0;
  REG_BG3PC = 0;
  REG_BG3PD = 0x100;
  REG_BG3X = 0;
  REG_BG3Y = 0;

  videoSetModeSub(MODE_3_2D | DISPLAY_BG3_ACTIVE);
  vramSetBankC(VRAM_C_SUB_BG);
  REG_BG3CNT_SUB = BG_BMP16_256x256;
  REG_BG3PA_SUB = 0x100;
  REG_BG3PB_SUB = 0;
  REG_BG3PC_SUB = 0;
  REG_BG3PD_SUB = 0x100;
}

// Switches the screens off until the user taps, and after four minutes the DS.
static void sleep()
{
  saveSettings();
  powerOff(POWER_ALL);
  gesture = NoGesture;
  int seconds = 0;
  frames = 0;
  while (gesture != Tap) {
    readGesture();
    swiWaitForVBlank();
    if (++frames == 60) {
      frames = 0;
      seconds++;
    }
    if (seconds == 240) powerOn(PM_SYSTEM_PWR);
  }
  powerOn(POWER_ALL);
}

int main()
{
  fatInitDefault();
  setUpScreens();
  dictionary = new DsDictionary;
  dictionary->openAll();
  MainScreen *screen = new MainScreen;
  screen->showStartPage();

  // for how long nothing was tapped or pressed, in steps of two seconds
  int untouched = 0, idle = 0;
  while (!screen->finished) {
    readGesture();
    if ((keysDown() & ~(KEY_TOUCH | KEY_LID)) || screen->isPlayingRecord()) idle = 0;
    if (gesture == Tap) {
      if (untouched > 30) {
        powerOn(POWER_ALL);
        gesture = NoGesture;
      }
      untouched = 0;
    }

    screen->tick();

    swiWaitForVBlank();
    if (++frames > 120) {
      frames = 0;
      untouched++;
      idle++;
      if (untouched > 30) powerOff(POWER_LCD);
      if (untouched >= 30 && idle >= 60) {
        sleep();
        untouched = idle = 0;
      }
    }
    if (penDown) heldFrames++;
    gesture = NoGesture;
  }
  return 0;
}
