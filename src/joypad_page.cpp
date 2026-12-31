#include "joypad_page.h"
#include <stdlib.h>
#include <string.h>
#include "gfx.h"
#include "input.h"
#include "main_screen.h"
#include "settings.h"
#include "text.h"

static const uint Cross = KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT;
static const u8 MadeFromCross = 0x10;    // flag of a circle pad packet

JoypadPage::JoypadPage(u8 x0, u8 x1, u8 y0, u8 y1, MainScreen *owner) : Widget(x0, x1, y0, y1), owner(owner)
{
  menu = new IconBar(0, 31, 0, 1);
  menu->add(homeBitmap);
  menu->add(connectBitmap);
  menu->add(disconnectBitmap);
  menu->add(responseUpBitmap);
  menu->add(responseDownBitmap);

  serverBar = new IconBar(12, 31, 4, 5);
  serverBar->add(server1Bitmap);
  serverBar->add(server2Bitmap);
  serverBar->add(server3Bitmap);
  serverBar->add(server4Bitmap);
  serverBar->add(serverAllBitmap);

  mouseBar = new IconBar(0, 31, 6, 7);
  mouseBar->lineColor = Black;
  mouseBar->add(buttonLBitmap);
  mouseBar->add(button2Bitmap);
  mouseBar->add(mouse3Bitmap);
  mouseBar->add(mouse2Bitmap);
  mouseBar->add(mouse1Bitmap);
  mouseBar->add(digitKeysBitmap);
  mouseBar->add(buttonRBitmap);
  mouseBar->add(button2Bitmap);

  cpadBar = new IconBar(0, 31, 8, 9);
  cpadBar->lineColor = Black;
  cpadBar->add(cpadOnOffBitmap);
  cpadBar->add(cpadKeysBitmap);

  cstickBar = new IconBar(8, 31, 8, 9);
  cstickBar->lineColor = Black;
  cstickBar->add(cstickOnOffBitmap);
  cstickBar->add(cstickRotateBitmap);
  cstickBar->add(cstick3Bitmap);
  cstickBar->add(cstick2Bitmap);
  cstickBar->add(cstick1Bitmap);

  recorderBars[0] = new IconBar(1, 8, 10, 11);
  recorderBars[1] = new IconBar(16, 23, 10, 11);
  for (IconBar *bar : recorderBars) {
    bar->add(stopBitmap);
    bar->add(playBitmap);
  }
  recorderTexts[0] = new Label(9, 15, 11, 11);
  recorderTexts[1] = new Label(24, 30, 11, 11);

  background = new Label(0, 31, 2, 11);
  serverText = new Label(0, 5, 2, 3);
  serverText->yOff = 8;
  serverText->putText("i:p[1]");
  url = new Label(6, 31, 2, 3);
  url->yOff = 8;
  url->tx0++;
  url->ty1--;
  url->fromOrigin = true;
  url->setColors(Black, FieldColor);
  url->addSelection();
  url->setEditable();
  url->putText(settings.url(0));
  keys = new KeyPad(0, 31, 7, 11, url);
  askBox = new AskBox;

  log = new Label(0, 31, 1, 8);
  log->useTopScreen();
  info = new Label(0, 31, 9, 10);
  info->useTopScreen();
  status = new Label(0, 29, 11, 11);
  status->useTopScreen();
  activity = new Label(30, 31, 11, 11);
  activity->useTopScreen();

  net = new Net(status);
  for (int i = 0; i < 2; i++) recorders[i] = new Recorder(i + 1, net, recorderTexts[i]);
}

// ---- showing ----

void JoypadPage::show()
{
  visible = true;
  background->show();
  serverText->show();
  url->show();
  if (server != Net::AllServers) url->putText(settings.url(server));
  serverBar->show();
  menu->show();
  status->show();
  activity->show();
  info->show();
  log->show();
  showSettings();
  showControls();
}

void JoypadPage::hide()
{
  visible = false;
  background->hide();
  serverText->hide();
  url->hide();
  serverBar->hide();
  menu->hide();
  status->hide();
  activity->hide();
  info->hide();
  log->hide();
  mouseBar->hide();
  cpadBar->hide();
  cstickBar->hide();
  showRecorders(false);
  keys->hide();
  askBox->close();
}

// The keyboard for the address, or when a server is connected the bars.
void JoypadPage::showControls()
{
  if (net->isConnected(server)) {
    keys->hide();
    mouseBar->show();
    cpadBar->show();
    cstickBar->show();
    showRecorders(true);
  }
  else {
    mouseBar->hide();
    cpadBar->hide();
    cstickBar->hide();
    showRecorders(false);
    keys->show();
  }
}

void JoypadPage::showRecorders(bool v)
{
  for (int i = 0; i < 2; i++) {
    recorderBars[i]->setVisible(v);
    recorderTexts[i]->setVisible(v);
  }
}

void JoypadPage::showSettings()
{
  static const char *const rates[] = {
    "respons[1 ] 1:1 very low ", "respons[2 ] 1:10 low", "respons[3 ] 1:20 medium",
    "respons[4 ] 1:30 high", "respons[5 ] 1:60 very high"
  };
  static const char *const swaps[] = {
    "\ninvert [ OFF ]",
    "\ninvert [ ON 1] UDLR <-> XBYA, L1 <-> R1, cpad <-> cstick",
    "\ninvert [ ON 2] UDLR <-> XBYA, L1 <-> R1"
  };
  char s[0x40];

  log->putText(rates[settings.rate - 1]);
  log->print(swaps[swap]);

  log->print(settings.cpadOff ? "\ncpad   [ OFF ]" : "\ncpad   [ ON  ]");
  log->print(settings.cpadUse ? "<+ U D L R >" : "< cpad >");
  log->print("< cpad >");

  log->print(settings.cstickOff ? "\ncstick [ OFF ]" : "\ncstick [ ON  ]");
  if (settings.cstickUse == 0) log->print("< cstick >");
  else if (settings.cstickUse == 1) {
    snprintf(s, sizeof s, "<+ Y X B A >< speed %d >", settings.cstickSpeed);
    log->print(s);
  }
  else log->print("< gyroscope >");
  if (settings.cstickRotate) log->print("< left rotate >");

  if (settings.mouse) {
    snprintf(s, sizeof s, "\nmouse  [ ON  ]< move-YBXA;L1,R1-off >< speed %d >", settings.mouse);
    log->print(s);
  }
  else log->print("\nmouse  [ OFF ]");
  log->print(settings.startKeys ? "\n12..-= [ ON  ] START+UDLR, SELECT+UDLR" : "\n12..-= [ OFF ]");
  log->print(settings.cpadKeys ? "\ncpad to key [ ON  ]" : "\ncpad to key [ OFF ]");

  log->print("\nserver :");
  for (int i = 0; i < Net::Servers; i++) {
    snprintf(s, sizeof s, " %d%s", i + 1, net->connected[i] ? "[/]" : "[X]");
    log->print(s);
  }
  log->draw();
}

void JoypadPage::saveAndShowSettings()
{
  saveSettings();
  showSettings();
}

void JoypadPage::showWifi()
{
  char s[0x40] = "wfc: [X]\n";
  if (net->wifiOk) snprintf(s, sizeof s, "wfc: [/] ip =%s\nmac=%s", net->ipText, net->macText);
  info->putText(s);
  info->draw();
}

// ---- the servers ----

void JoypadPage::chooseServer(int number)
{
  char s[0x20] = "i:p[A]";
  if (number != Net::AllServers) sprintf(s, "i:p[%d]", number + 1);
  server = number;
  serverText->putText(s);
  serverText->draw();
  if (number == Net::AllServers) url->putText(" ALL");
  else {
    url->putText(settings.url(number));
    showControls();
  }
}

void JoypadPage::connectServer()
{
  if (server == Net::AllServers) return;
  net->connectWifi();
  releaseAll();
  if (!net->isConnected(server)) {
    net->connectServer(server, url->buf);
    showControls();
    copyString(settings.url(server), 0x1f, url->buf);
    saveSettings();
  }
  releaseAll();
  showWifi();
  showSettings();
}

void JoypadPage::disconnectServer()
{
  bool crossHeld = settings.cpadUse && (keysHeld() & Cross);
  releaseAll(crossHeld ? MadeFromCross : 0);
  net->close(server);
  for (Recorder *recorder : recorders) {
    recorder->stopRecording();
    recorder->stopPlaying();
  }
  showControls();
  showWifi();
  showSettings();
}

// ---- the pen ----

void JoypadPage::handleQuestion()
{
  askBox->handlePen();
  if (askBox->answer == AskBox::None) return;
  if (askBox->answer == AskBox::Ok) recorders[askedRecorder]->record();
  askBox->close();
  gesture = NoGesture;
  mouseBar->show();
  showRecorders(true);
  serverText->show();
  url->show();
  menu->show();
}

void JoypadPage::handleMenu()
{
  switch (menu->tappedIcon()) {
  case 0:
    owner->showStartPage();
    break;
  case 1:
    connectServer();
    break;
  case 2:
    disconnectServer();
    break;
  case 3:
    if (settings.rate < 5) settings.rate++;
    saveAndShowSettings();
    break;
  case 4:
    if (settings.rate > 1) settings.rate--;
    saveAndShowSettings();
    break;
  // the bar has two more fields without a picture
  case 5:
    swap = (swap + 1) % 3;
    showSettings();
    break;
  case 6:
    settings.cpadKeys = !settings.cpadKeys;
    if (settings.cpadKeys) settings.cpadOff = true;
    saveAndShowSettings();
    break;
  }
}

void JoypadPage::handleServerBar()
{
  int icon = serverBar->tappedIcon();
  if (icon < Net::Servers) chooseServer(icon);
  else if (icon == Net::Servers) chooseServer(Net::AllServers);
}

void JoypadPage::handleMouseBar()
{
  int icon = mouseBar->tappedIcon();
  mouseLeft = mouseBar->hover == 0 || mouseBar->hover == 1;
  mouseRight = mouseBar->hover == 6 || mouseBar->hover == 7;

  if (icon >= 2 && icon <= 4) {
    int speed = 5 - icon;
    if (settings.mouse == speed) settings.mouse = 0;
    else {
      settings.mouse = speed;
      settings.cstickUse = 0;
    }
    saveAndShowSettings();
  }
  else if (icon == 5) {
    settings.startKeys = !settings.startKeys;
    saveAndShowSettings();
  }
}

void JoypadPage::handleCpadBar()
{
  static const u8 noButtons[3] = {};
  switch (cpadBar->tappedIcon()) {
  case 0:
    sendButtonPacket(noButtons);
    sendCpadPacket({});
    settings.cpadOff = !settings.cpadOff;
    if (!settings.cpadOff) settings.cpadKeys = 0;
    saveAndShowSettings();
    break;
  case 1:
    settings.cpadUse = !settings.cpadUse;
    saveAndShowSettings();
    break;
  }
}

void JoypadPage::handleCstickBar()
{
  int icon = cstickBar->tappedIcon();
  switch (icon) {
  case 0:
    sendCstickPacket({});
    settings.cstickOff = !settings.cstickOff;
    break;
  case 1:
    settings.cstickRotate = !settings.cstickRotate;
    break;
  case 2:
  case 3:
  case 4: {
    int speed = 5 - icon;
    if (settings.cstickUse == 0 || (settings.cstickUse == 1 && settings.cstickSpeed != speed)) {
      settings.cstickUse = 1;
      settings.cstickSpeed = speed;
      settings.mouse = 0;
    }
    else settings.cstickUse = 0;
    break;
  }
  case 5:                    // without a picture: a DS has no gyroscope
    settings.cstickUse = settings.cstickUse == 0 ? 2 : 0;
    break;
  default:
    return;
  }
  saveAndShowSettings();
}

void JoypadPage::handleRecorderBar(int i)
{
  Recorder *recorder = recorders[i];
  switch (recorderBars[i]->tappedIcon()) {
  case 0:
    if (recorder->isRecording()) recorder->stopRecording();
    else if (!recorder->isPlaying()) {
      askedRecorder = i;
      askBox->ask("record ?");
    }
    break;
  case 1:
    if (recorder->isPlaying()) recorder->stopPlaying();
    else recorder->play();
    break;
  }
}

void JoypadPage::tick()
{
  if (visible) {
    handleQuestion();
    handleMenu();
    handleCpadBar();
    handleCstickBar();
    handleServerBar();
    handleRecorderBar(0);
    handleRecorderBar(1);
    url->handlePen();
    keys->handlePen();
    if (keys->takeKey() == KeyPad::Enter) connectServer();
    handleMouseBar();
  }
  if (net->isConnected(server)) sendInput();
  if (visible)
    for (Recorder *recorder : recorders) recorder->tick();
}

// ---- the packets ----

// Input that didn't change is sent again every so many frames.
bool JoypadPage::isResendTime()
{
  static const u8 intervals[] = {60, 6, 3, 2, 1};
  return (frames + 1) % intervals[settings.rate - 1] == 0;
}

// Shows in the corner of the top screen that something is sent.
void JoypadPage::flash(u16 c)
{
  activity->color = blink ? c : White;
  activity->draw();
  blink = !blink;
}

void JoypadPage::sendButtonPacket(const u8 *buttons)
{
  const u8 packet[5] = {'a', buttons[0], buttons[1], buttons[2], 0};
  net->send(packet, sizeof packet, server);
}

void JoypadPage::sendStickPacket(char type, Stick stick, u8 flags)
{
  if (swap != SwapNothing) stick = {-stick.x, -stick.y};
  if (stick.x < 0) flags |= 1;
  if (stick.y < 0) flags |= 2;
  const u8 packet[5] = {(u8)type, flags, (u8)abs(stick.x), (u8)abs(stick.y), 0};
  net->send(packet, sizeof packet, server);
}

void JoypadPage::sendCpadPacket(Stick stick, u8 flags)
{
  sendStickPacket(swap == SwapAll ? 'c' : 'b', stick, flags);
  if (cpadMoved) flash(0x7c00);
}

void JoypadPage::sendCstickPacket(Stick stick)
{
  sendStickPacket(swap == SwapAll ? 'b' : 'c', stick);
  if (cstickMoved) flash(0x1f);
}

void JoypadPage::sendMousePacket(Stick stick)
{
  sendStickPacket('d', stick);
  if (cstickMoved) flash(0x7c1f);
}

// Tells the server that nothing is pressed.
void JoypadPage::releaseAll(u8 cpadFlags)
{
  if (!net->wifiOk) return;
  static const u8 noButtons[3] = {};
  sendButtonPacket(noButtons);
  sendCpadPacket({}, cpadFlags);
  sendCstickPacket({});
  sendMousePacket({});
}

// ---- the input ----

// A key's bit in the button packet, and the one it has when the hands are swapped.
struct Button { uint key; u8 byte, bit, swapped; };
static const Button crossButtons[] = {
  {KEY_UP, 0, 0x80, 0x04}, {KEY_DOWN, 0, 0x40, 0x02}, {KEY_LEFT, 0, 0x20, 0x01}, {KEY_RIGHT, 0, 0x10, 0x08}
};
static const Button letterButtons[] = {
  {KEY_Y, 0, 0x08, 0x10}, {KEY_B, 0, 0x04, 0x80}, {KEY_X, 0, 0x02, 0x40}, {KEY_A, 0, 0x01, 0x20}
};
static const Button otherButtons[] = {
  {KEY_L, 1, 0x80, 0x40}, {KEY_R, 1, 0x40, 0x80}
};

void JoypadPage::sendInput()
{
  scanKeys();
  uint held = keysHeld();
  sendButtons(held);
  if (settings.cpadUse && !settings.cpadOff) sendCpad(held);
  if (settings.cstickUse == 1 && !settings.cstickOff) sendCstick(held);
  sendMouse(held);
}

void JoypadPage::sendButtons(uint held)
{
  u8 buttons[3] = {};
  auto press = [&](const Button &b) {
    if (held & b.key) buttons[b.byte] |= swap == SwapNothing ? b.bit : b.swapped;
  };

  // START and SELECT with the cross type digits
  bool digits = settings.startKeys && (held & Cross) && (held & (KEY_START | KEY_SELECT));
  if (digits) {
    int cross = 0;
    if (held & KEY_UP) cross |= 8;
    if (held & KEY_DOWN) cross |= 4;
    if (held & KEY_LEFT) cross |= 2;
    if (held & KEY_RIGHT) cross |= 1;
    if (held & KEY_START) buttons[2] |= cross << 4;
    if (held & KEY_SELECT) buttons[2] |= cross;
  }
  else {
    if (held & KEY_SELECT) buttons[1] |= 0x20;
    if (held & KEY_START) buttons[1] |= 0x10;
  }
  if (!digits && !settings.cpadUse)
    for (const Button &b : crossButtons) press(b);
  if (!settings.cstickUse && !settings.mouse)
    for (const Button &b : letterButtons) press(b);
  for (const Button &b : otherButtons) press(b);
  if (mouseLeft) buttons[1] |= swap == SwapNothing ? 0x08 : 0x04;
  if (mouseRight) buttons[1] |= swap == SwapNothing ? 0x04 : 0x08;

  bool changed = memcmp(buttons, sentButtons, sizeof buttons) != 0;
  if (!changed && (!isResendTime() || isPlayingRecord())) return;
  memcpy(sentButtons, buttons, sizeof buttons);
  sendButtonPacket(buttons);
  for (Recorder *recorder : recorders) recorder->buttonsSent(buttons);
  if (changed) flash(0x3e0);
}

// How far a stick is moved by keys: straight or, with two of them, diagonally.
struct Reach { int straight, diagonal; };
static const Reach reaches[] = {{0x37, 0x27}, {0x55, 0x3c}, {0x9c, 0x6e}};    // by speed

static const Reach &reachOf(int speed)
{
  return reaches[speed == 1 || speed == 2 ? speed - 1 : 2];
}

// The keys pressed as a stick. With three of them the first pair counts.
static Stick stickFromKeys(uint held, uint up, uint down, uint left, uint right, const Reach &reach)
{
  const int s = reach.straight, d = reach.diagonal;
  auto pressed = [&](uint keys) { return (held & keys) == keys; };
  if (pressed(up | right)) return {d, d};
  if (pressed(right | down)) return {d, -d};
  if (pressed(down | left)) return {-d, -d};
  if (pressed(left | up)) return {-d, d};
  if (pressed(up)) return {0, s};
  if (pressed(down)) return {0, -s};
  if (pressed(left)) return {-s, 0};
  if (pressed(right)) return {s, 0};
  return {};
}

static Stick stickFromLetters(uint held, int speed)
{
  return stickFromKeys(held, KEY_X, KEY_B, KEY_Y, KEY_A, reachOf(speed));
}

void JoypadPage::sendCpad(uint held)
{
  Stick stick = stickFromKeys(held, KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, reachOf(3));
  cpadMoved = !(stick == sentCpad);
  if (cpadMoved || isResendTime()) sendCpadPacket(stick, held & Cross ? MadeFromCross : 0);
  sentCpad = stick;
}

void JoypadPage::sendCstick(uint held)
{
  Stick stick = stickFromLetters(held, settings.cstickSpeed);
  cstickMoved = !(stick == sentCstick);
  if (cstickMoved || isResendTime()) sendCstickPacket(settings.cstickRotate ? Stick{-stick.y, stick.x} : stick);
  sentCstick = stick;
}

// L and R hold the mouse still.
void JoypadPage::sendMouse(uint held)
{
  if (!settings.mouse) return;
  Stick stick;
  if (!(held & (KEY_L | KEY_R))) stick = stickFromLetters(held, settings.mouse);
  if (!(stick == sentMouse) || isResendTime()) sendMousePacket(stick);
  sentMouse = stick;
}
