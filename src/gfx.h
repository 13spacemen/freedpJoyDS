// The pictures and fonts, 16 bits a pixel. Their numbers are made from gfx/*.png by scripts/gfx.py when the program is built.
#pragma once
#include <nds.h>

// The fonts. A glyph is 17 halfwords: its width, then for each of 8 columns the upper and the lower 8 pixels.
u16 latinFont[95 * 17] = {
#include "gfx/latin.inc"
};
u16 thaiFont[91 * 17] = {
#include "gfx/thai.inc"
};
u16 symbolsFont[51 * 17] = {
#include "gfx/symbols.inc"
};
u16 keycapsFont[40 * 17] = {
#include "gfx/keycaps.inc"
};

// The icons
u16 pageTextIcon[64 * 64] = {
#include "gfx/pageText.inc"
};
u16 pageDictionaryIcon[64 * 64] = {
#include "gfx/pageDictionary.inc"
};
u16 pageJoypadIcon[64 * 64] = {
#include "gfx/pageJoypad.inc"
};
u16 homeIcon[32 * 32] = {
#include "gfx/home.inc"
};
u16 connectIcon[32 * 32] = {
#include "gfx/connect.inc"
};
u16 disconnectIcon[32 * 32] = {
#include "gfx/disconnect.inc"
};
u16 responseUpIcon[32 * 32] = {
#include "gfx/responseUp.inc"
};
u16 responseDownIcon[32 * 32] = {
#include "gfx/responseDown.inc"
};
u16 server1Icon[32 * 32] = {
#include "gfx/server1.inc"
};
u16 server2Icon[32 * 32] = {
#include "gfx/server2.inc"
};
u16 server3Icon[32 * 32] = {
#include "gfx/server3.inc"
};
u16 server4Icon[32 * 32] = {
#include "gfx/server4.inc"
};
u16 serverAllIcon[32 * 32] = {
#include "gfx/serverAll.inc"
};
u16 buttonLIcon[32 * 32] = {
#include "gfx/buttonL.inc"
};
u16 button2Icon[32 * 32] = {
#include "gfx/button2.inc"
};
u16 mouse3Icon[32 * 32] = {
#include "gfx/mouse3.inc"
};
u16 mouse2Icon[32 * 32] = {
#include "gfx/mouse2.inc"
};
u16 mouse1Icon[32 * 32] = {
#include "gfx/mouse1.inc"
};
u16 digitKeysIcon[32 * 32] = {
#include "gfx/digitKeys.inc"
};
u16 buttonRIcon[32 * 32] = {
#include "gfx/buttonR.inc"
};
u16 cpadOnOffIcon[32 * 32] = {
#include "gfx/cpadOnOff.inc"
};
u16 cpadKeysIcon[32 * 32] = {
#include "gfx/cpadKeys.inc"
};
u16 cstickOnOffIcon[32 * 32] = {
#include "gfx/cstickOnOff.inc"
};
u16 cstickRotateIcon[32 * 32] = {
#include "gfx/cstickRotate.inc"
};
u16 cstick3Icon[32 * 32] = {
#include "gfx/cstick3.inc"
};
u16 cstick2Icon[32 * 32] = {
#include "gfx/cstick2.inc"
};
u16 cstick1Icon[32 * 32] = {
#include "gfx/cstick1.inc"
};
u16 stopIcon[32 * 32] = {
#include "gfx/stop.inc"
};
u16 playIcon[32 * 32] = {
#include "gfx/play.inc"
};
u16 folderIcon[32 * 32] = {
#include "gfx/folder.inc"
};
u16 split12Icon[32 * 32] = {
#include "gfx/split12.inc"
};
u16 split13Icon[32 * 32] = {
#include "gfx/split13.inc"
};
u16 split123Icon[32 * 32] = {
#include "gfx/split123.inc"
};
u16 textToDictionaryIcon[32 * 32] = {
#include "gfx/textToDictionary.inc"
};
u16 historyIcon[32 * 32] = {
#include "gfx/history.inc"
};
u16 fileIcon[32 * 32] = {
#include "gfx/file.inc"
};
u16 speakerIcon[32 * 16] = {
#include "gfx/speaker.inc"
};
u16 wordBackIcon[32 * 16] = {
#include "gfx/wordBack.inc"
};
u16 wordForwardIcon[32 * 16] = {
#include "gfx/wordForward.inc"
};
u16 lineUpIcon[32 * 16] = {
#include "gfx/lineUp.inc"
};
u16 lineDownIcon[32 * 16] = {
#include "gfx/lineDown.inc"
};
u16 eTextIcon[32 * 16] = {
#include "gfx/eText.inc"
};
u16 aboutIcon[32 * 32] = {
#include "gfx/about.inc"
};
u16 barsIcon[32 * 32] = {
#include "gfx/bars.inc"
};
u16 clearHistoryIcon[32 * 32] = {
#include "gfx/clearHistory.inc"
};
u16 exitIcon[32 * 32] = {
#include "gfx/exit.inc"
};

// Pictures the program carries but never shows. The compiler puts them into the program in reverse order.
u16 diskIcon[32 * 16] = {
#include "gfx/disk.inc"
};
u16 eDictionaryHistoryIcon[32 * 32] = {
#include "gfx/eDictionaryHistory.inc"
};
u16 zoom1Icon[32 * 32] = {
#include "gfx/zoom1.inc"
};
u16 zoom15Icon[32 * 32] = {
#include "gfx/zoom15.inc"
};
u16 zoom2Icon[32 * 32] = {
#include "gfx/zoom2.inc"
};
u16 blankIcon[32 * 32] = {
#include "gfx/blank.inc"
};
u16 eTextLargeIcon[32 * 32] = {
#include "gfx/eTextLarge.inc"
};
u16 diskLargeIcon[32 * 32] = {
#include "gfx/diskLarge.inc"
};
u16 speakerLargeIcon[32 * 32] = {
#include "gfx/speakerLarge.inc"
};
u16 readAloudIcon[32 * 32] = {
#include "gfx/readAloud.inc"
};
u16 joypadIcon[32 * 32] = {
#include "gfx/joypad.inc"
};
u16 keyboardIcon[32 * 32] = {
#include "gfx/keyboard.inc"
};
u16 homeGreenIcon[32 * 32] = {
#include "gfx/homeGreen.inc"
};
u16 noRepeatIcon[32 * 32] = {
#include "gfx/noRepeat.inc"
};
u16 cpadKeysAccelIcon[32 * 32] = {
#include "gfx/cpadKeysAccel.inc"
};
u16 cpadAccelIcon[32 * 32] = {
#include "gfx/cpadAccel.inc"
};
u16 roundButtonIcon[32 * 32] = {
#include "gfx/roundButton.inc"
};
u16 swapScreensIcon[32 * 32] = {
#include "gfx/swapScreens.inc"
};
u16 cpadToKeyIcon[32 * 32] = {
#include "gfx/cpadToKey.inc"
};
u16 gyroscopeIcon[32 * 32] = {
#include "gfx/gyroscope.inc"
};
u16 cameraIcon[64 * 64] = {
#include "gfx/camera.inc"
};
