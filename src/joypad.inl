
// the repeat rates that belong to the speed setting
inline void JoypadPage::applyRate()
{
    if (settings.rate == 1) interval = 60;
    else if (settings.rate == 2) interval = 6;
    else if (settings.rate == 3) interval = 3;
    else if (settings.rate == 4) interval = 2;
    else if (settings.rate == 5) interval = 1;
    if (settings.rate == 1) interval2 = 6;
    else if (settings.rate == 2) interval2 = 5;
    else if (settings.rate == 3) interval2 = 3;
    else if (settings.rate == 4) interval2 = 2;
    else if (settings.rate == 5) interval2 = 1;
}

// The settings as text in a label, one line each, and which servers answer.
inline void JoypadPage::showSettings()
{

  if (settings.rate == 5) log->putText("respons[5 ] 1:60 very high");
  else if (settings.rate == 4) log->putText("respons[4 ] 1:30 high");
  else if (settings.rate == 3) log->putText("respons[3 ] 1:20 medium");
  else if (settings.rate == 2) log->putText("respons[2 ] 1:10 low");
  else if (settings.rate == 1) log->putText("respons[1 ] 1:1 very low ");
  if (stickMode == 0) log->print("\ninvert [ OFF ]");
  else if (stickMode == 1) log->print("\ninvert [ ON 1] UDLR <-> XBYA, L1 <-> R1, cpad <-> cstick");
  else if (stickMode == 2) log->print("\ninvert [ ON 2] UDLR <-> XBYA, L1 <-> R1");
  if (!settings.cpadOff) log->print("\ncpad   [ ON  ]");
  else log->print("\ncpad   [ OFF ]");
  if (settings.cpadUse == 0) log->print("< cpad >");
  else if (settings.cpadUse == 1) log->print("<+ U D L R >");
  else if (settings.cpadUse == 2) log->print("<+ accelerometer >");
  if (settings.cpadAccel == 0) log->print("< cpad >");
  else if (settings.cpadAccel == 1) log->print("< accel X-axis & Y-axis >");
  else if (settings.cpadAccel == 2) log->print("< accel only Y-axis >");
  else if (settings.cpadAccel == 3) log->print("< accel A B & Y-axis >");
  if (settings.cpadUntouch) log->print("< untouch by R1 >");
  if (!settings.cstickOff) log->print("\ncstick [ ON  ]");
  else log->print("\ncstick [ OFF ]");
  if (settings.cstickUse == 0) log->print("< cstick >");
  else if (settings.cstickUse == 1) {
    log->print("<+ Y X B A >");
    if (settings.cstickSpeed == 1) log->print("< speed 1 >");
    else if (settings.cstickSpeed == 2) log->print("< speed 2 >");
    else log->print("< speed 3 >");
  }
  else if (settings.cstickUse == 2) log->print("< gyroscope >");
  if (settings.cstickRotate == 1) log->print("< left rotate >");
  log->print("\n");
  if (settings.mouse == 0) {
    if (!mouseWaits) log->print("mouse  [ OFF ]");
    else log->print("mouse  [ suspend ]");
  }
  else if (settings.mouse == 1) log->print("mouse  [ ON  ]< move-YBXA;L1,R1-off >< speed 1 >");
  else if (settings.mouse == 2) log->print("mouse  [ ON  ]< move-YBXA;L1,R1-off >< speed 2 >");
  else if (settings.mouse == 3) log->print("mouse  [ ON  ]< move-YBXA;L1,R1-off >< speed 3 >");
  else if (settings.mouse == 7) log->print("mouse  [ ON  ]< move-gyroscope >");
  else if (settings.mouse == 8) log->print("mouse  [ ON  ]< move-gyroscope;L1,R1-off >");
  else if (settings.mouse == 9) log->print("mouse  [ ON  ]< move-cstick >");
  log->print("\n");
  if (settings.startKeys == 0) log->print("12..-= [ OFF ]");
  else if (settings.startKeys == 1) log->print("12..-= [ ON  ] START+UDLR, SELECT+UDLR");
  log->print("\n");
  if (settings.cpadKeys == 0) log->print("cpad to key [ OFF ]");
  else if (settings.cpadKeys == 1) log->print("cpad to key [ ON  ]");
  log->print("\n");
  log->print("server : 1");
  if (net->connected[0]) log->print("[/]");
  else log->print("[X]");
  log->print(" 2");
  if (net->connected[1]) log->print("[/]");
  else log->print("[X]");
  log->print(" 3");
  if (net->connected[2]) log->print("[/]");
  else log->print("[X]");
  log->print(" 4");
  if (net->connected[3]) log->print("[/]");
  else log->print("[X]");
  log->draw();
}

// shows the controls that fit the connection
inline void JoypadPage::showUrl()
{
  if (slot == 0) url->putText(settings.url0);
  else if (slot == 1) url->putText(settings.url1);
  else if (slot == 2) url->putText(settings.url2);
  else if (slot == 3) url->putText(settings.url3);
}
inline void JoypadPage::showControls()
{
  if (net->isConnected(slot)) {
    keys->hide();
    keys->drawKeyboard();
    mouse->show();
    cpad->show();
    cstick->show();
    showRecorders(true);
  }
  else {
    mouse->hide();
    cpad->hide();
    cstick->hide();
    showRecorders(false);
    keys->show();
    keys->drawKeyboard();
  }
}

// shows or hides the joypad page
inline void JoypadPage::setJoypadVisible(bool v)
{
  visible = v;
  mouse->hide();
  cpad->hide();
  cstick->hide();
  ask->close();
  showRecorders(false);
  setLabelVisible(unusedLabel, v);
  keys->visible = v;
  if (v) {
    keys->drawKeyboard();
    setLabelVisible(slotText, v);
    setLabelVisible(url, v);
    servers->show();
    setLabelVisible(networkStatus, v);
    setLabelVisible(activity, v);
    setLabelVisible(info, v);
    menu->show();
  }
  else {
    keys->eraseBox();
    setLabelVisible(slotText, v);
    setLabelVisible(url, v);
    servers->hide();
    setLabelVisible(networkStatus, v);
    setLabelVisible(activity, v);
    setLabelVisible(info, v);
    menu->hide();
  }
  showUrl();
  setLabelVisible(log, v);
  showSettings();
  showControls();
}

// a new text for the box
inline void AskBox::setText(const char *s)
{
  *buf = 0;
  appendText(buf, bufSize, s);
  textEnd = textLen = strlen(buf);
  textStart = 0;
  drawCaret();
}
inline void AskBox::show()
{
  answer = -1;
  lastAnswer = -1;
  visible = true;
  gesture = -1;
  drawCaret();
}
inline void Rec::play()
{
  if (!playing && !recording) {
    if (!remote) {
      fp = fopen(file, "rb");
      if (!fp) return;                     // nothing recorded yet
      playing = true;
      if (fread(&nextFrame, 1, 4, fp) == 4) fread(cmd, 1, 3, fp);
      else { playing = false; closeFile(); }
      frame = 0;
      label->color = 0x3e0;
      if (name[0] == '1') playFlag[0] = true;
      else if (name[1] == '2') playFlag[1] = true;
      else if (name[2] == '3') playFlag[2] = true;
      else if (name[2] == '4') playFlag[3] = true;
    }
    else {
      playing = true;
      cmd[0] = 'c'; cmd[1] = '0'; cmd[2] = '2';
      if (net->connected[0]) {
        ::send(net->tcp[0], cmd, 3, 0);
        ::send(net->tcp[0], "\n", 3, 0);    // sic: 3 bytes
      }
    }
  }
}
inline void JoypadPage::handleRecorder(int k)
{

  if (recBar[k]->visible) recBar[k]->tapIcons();
  recIcon = recBar[k]->take();
  if (recIcon == 0) {
    if (!rec[k]->recording) {
      if (!rec[k]->playing) {
        askSlot = k;
        ask->setText("record ?");
        ask->show();
      }
    }
    else rec[k]->stopRecord();
  }
  else if (recIcon == 1) {
    if (!rec[k]->playing && !rec[k]->recording) rec[k]->play();
    else rec[k]->stopPlay();
  }
}

// sends the circle pad
inline void JoypadPage::sendStick1(short x, short y, bool l, bool r)
{
    if (stickMode == 0) stickPkt[0] = 'b';
    else if (stickMode == 1) {
        stickPkt[0] = (settings.mouse == 7 || settings.mouse == 8) ? 'd' : 'c';
        x = -x; y = -y;
    } else if (stickMode == 2) {
        stickPkt[0] = 'b';
        x = -x; y = -y;
    }
    stickPkt[1] = 0;
    stickPkt[2] = x;
    stickPkt[3] = y;
    stickPkt[5] = 0;
    if (x < 0) { stickPkt[1] |= 1; stickPkt[2] = -x; }
    if (y < 0) { stickPkt[1] |= 2; stickPkt[3] = -y; }
    if (l) stickPkt[1] |= 0x10;
    if (r) stickPkt[1] |= 0x80;
    net->send(stickPkt, 5, slot);
    if (blinkStick1) {
        if (blink) {
            activity->color = 0x7c00;
            activity->draw();
            blink = false;
        } else {
            activity->color = 0x7fff;
            activity->draw();
            blink = true;
        }
    }
}

// sends the c-stick
inline void JoypadPage::sendStick2(short x, short y)
{
    if (stickMode == 0) stickPkt[0] = 'c';
    else if (stickMode == 1) { stickPkt[0] = 'b'; x = -x; y = -y; }
    else if (stickMode == 2) { stickPkt[0] = 'c'; x = -x; y = -y; }
    stickPkt[1] = 0;
    stickPkt[2] = x;
    stickPkt[3] = y;
    stickPkt[5] = 0;
    u8 f = 2;              // flags if y < 0
    if (x < 0) { stickPkt[1] = 1; stickPkt[2] = -x; f = 3; }
    if (y < 0) { stickPkt[1] = f; stickPkt[3] = -y; }
    net->send(stickPkt, 5, slot);
    if (blinkStick2) {
        if (blink) {
            activity->color = 0x1f;
            activity->draw();
            blink = false;
        } else {
            activity->color = 0x7fff;
            activity->draw();
            blink = true;
        }
    }
}

// tells the server that nothing is pressed
inline void JoypadPage::sendNeutral()
{
    if (net->wifiOk) {
        btnPkt[0] = 'a';
        btnPkt[1] = 0;
        btnPkt[2] = 0;
        btnPkt[3] = 0;
        btnPkt[4] = 0;
        btnPkt[5] = 0;
        net->send(btnPkt, 5, slot);
        sendStick1(0, 0, false, false);
        sendStick2(0, 0);
        stickPkt[0] = 'd';
        stickPkt[1] = 0;
        stickPkt[2] = 0;
        stickPkt[3] = 0;
        stickPkt[5] = 0;
        net->send(stickPkt, 5, slot);
        if (blinkStick2) {
            if (blink) {
                activity->color = 0x7C1F;
                if (activity->visible > 0) activity->drawAll();   // sic: `> 0`
                blink = false;
            } else {
                activity->color = 0x7FFF;
                activity->draw();
                blink = true;
            }
        }
        info->putText("wfc: [/] ");
        info->print("ip =");
        info->print(net->ipText);
        info->print("\nmac=");
        info->print(net->macText);
    } else {
        info->putText("wfc: [X]\n");
    }
    info->draw();
}

// connects the chosen slot to its server
inline void Net::show(const char *s)
{
  if (status) {
    status->putText(s);
    status->draw();
  }
}
inline void Net::connectWifi()
{
  show("connecting access point");
  if (wifiOk) show(ipText);
  else {
    if (!Wifi_InitDefault(1)) show("can't connect access point");
    else {
      wifiOk = true;
      show("connect access point");
      uint ip = Wifi_GetIP();
      sprintf(ipText, "%d.%d.%d.%d", ip & 0xff, ip >> 8 & 0xff, ip >> 16 & 0xff, ip >> 24 & 0xff);
      const u8 *mac = g_envExtraInfo->wlmgr_macaddr;
      sprintf(macText, "%x:%x:%x:%x:%x:%x", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    }
  }
}
inline void Net::connectTcp(int slot, char *host, int port)
{
  hostent *h = host ? (hostent *)gethostbyname(host) : 0;
  if (!h) { show("can't connect server"); return; }
  show("creating socket");
  tcp[slot] = socket(AF_INET, SOCK_STREAM, 0);
  addr[slot].sin_family = AF_INET;
  addr[slot].sin_port = htons((u16)port);
  addr[slot].sin_addr.s_addr = *(u32 *)h->h_addr_list[0];
  show("connecting ...");
  short r = connect(tcp[slot], (sockaddr *)&addr[slot], 0x10);
  if (r != -1) {
    connected[slot] = true;
    show("connected");
  }
  else {
    closesocket(tcp[slot]);
    show("can't connect server");
  }
}
inline void Net::openUdp(int slot)
{
  udp[slot] = socket(AF_INET, SOCK_DGRAM, 0);
}
inline void JoypadPage::connectServer(const char *)      // the argument (a label's text at both calls) is not used
{

  if (slot > 8) return;
  net->connectWifi();
  sendNeutral();
  if (!net->isConnected(slot)) {
    splitResult = net->splitUrl(scheme, host, path, port, url->buf);
    net->connectTcp(slot, host, port);
    if (net->connected[slot]) net->openUdp(slot);
    showControls();
    if (slot == 0) strncpy(settings.url0, url->buf, 0x20);
    else if (slot == 1) strncpy(settings.url1, url->buf, 0x20);
    else if (slot == 2) strncpy(settings.url2, url->buf, 0x20);
    else if (slot == 3) strncpy(settings.url3, url->buf, 0x20);
    saveSettings();
  }
  sendNeutral();
  showSettings();
}

// sends a mouse movement
inline void JoypadPage::sendMouse(short x, short y, int left)
{
  stickPkt[0] = 'd';
  stickPkt[1] = 0;
  switch (stickMode) {
  case 1:
  case 2:
    x = -x;
    y = -y;
  }
  stickPkt[2] = x;
  stickPkt[3] = y;
  stickPkt[5] = 0;
  if (x < 0) { stickPkt[1] |= 1; stickPkt[2] = -x; }
  if (y < 0) { stickPkt[1] |= 2; stickPkt[3] = -y; }
  if (left) stickPkt[1] |= 0x80;
  net->send(stickPkt, 5, slot);
  if (blinkStick2) {
    if (blink) {
      activity->color = 0x7C1F;
      activity->draw();
      blink = false;
    }
    else {
      activity->color = 0x7FFF;
      activity->draw();
      blink = true;
    }
  }
}

#define TICK1 ((frames + 1) % interval == 0)
#define KEYSTICK(up, down, left, right, F, G) \
    if (up) d.ky = F; else if (down) d.ky = -F; else if (left) d.kx = -F; else if (right) d.kx = F; \
    if (up && right) { d.kx = G; d.ky = G; } \
    else if (right && down) { d.kx = G; d.ky = -G; } \
    else if (down && left) { d.kx = -G; d.ky = -G; } \
    else if (left && up) { d.kx = -G; d.ky = G; }
#define MOUSE(F, G) \
    if (keyX || tapX) m.y = F; else if (keyB || tapB) m.y = -F; else if (keyY || tapY) m.x = -F; else if (keyA || tapA) m.x = F; \
    if ((keyX && keyA) || (tapX && tapA)) { m.x = G; m.y = G; } \
    else if ((keyA && keyB) || (tapA && tapB)) { m.x = G; m.y = -G; } \
    else if ((keyB && keyY) || (tapB && tapY)) { m.x = -G; m.y = -G; } \
    else if ((keyY && keyX) || (tapY && tapX)) { m.x = -G; m.y = G; }
#define KEYSET (settings.cstickUse || (settings.mouse > 0 && settings.mouse < 7 && !((settings.mouse == 1 || settings.mouse == 2 || settings.mouse == 3) && (keyL || keyR))))
// reads the buttons and sticks and sends what changed
inline void JoypadPage::sendInput()
{
  if (!net->isConnected(slot)) return;
  bool l = left, r = right;
  scanKeys();
  padUp = false; padDown = false; padLeft = false; padRight = false; keyY = false; keyX = false; keyB = false; keyA = false;
  crossAsPad = false; keyL = false; keyR = false;
  uint k = keysHeld();
  held = k;
  up = (k & 0x40) != 0; down = (k & 0x80) != 0; leftKey = (k & 0x20) != 0; rightKey = (k & 0x10) != 0;
  select = (k & 4) != 0; start = (k & 8) != 0;
  buttons[0] = 0; buttons[1] = 0; buttons[2] = 0; buttons[3] = 0;
  if (k & 0x40) {
    if (!settings.cpadUse) { if (!(settings.startKeys == 1 && (select || start))) { if (stickMode == 0) buttons[0] |= 0x80; else buttons[0] |= 4; } }
    else { padUp = true; crossAsPad = true; }
  }
  if (k & 0x80) {
    if (!settings.cpadUse) { if (!(settings.startKeys == 1 && (select || start))) { if (stickMode == 0) buttons[0] |= 0x40; else buttons[0] |= 2; } }
    else { padDown = true; crossAsPad = true; }
  }
  if (k & 0x20) {
    if (!settings.cpadUse) { if (!(settings.startKeys == 1 && (select || start))) { if (stickMode == 0) buttons[0] |= 0x20; else buttons[0] |= 1; } }
    else { padLeft = true; crossAsPad = true; }
  }
  if (k & 0x10) {
    if (!settings.cpadUse) { if (!(settings.startKeys == 1 && (select || start))) { if (stickMode == 0) buttons[0] |= 0x10; else buttons[0] |= 8; } }
    else { padRight = true; crossAsPad = true; }
  }
  if (k & 0x800) { if (!KEYSET) { if (stickMode == 0) buttons[0] |= 8; else buttons[0] |= 0x10; } else keyY = true; }
  if ((k & 2) || tapB) { if (!KEYSET) { if (stickMode == 0) buttons[0] |= 4; else buttons[0] |= 0x80; } else keyB = true; }
  if (k & 0x400) { if (!KEYSET) { if (stickMode == 0) buttons[0] |= 2; else buttons[0] |= 0x40; } else keyX = true; }
  if ((k & 1) || tapA) { if (!KEYSET) { if (stickMode == 0) buttons[0] |= 1; else buttons[0] |= 0x20; } else keyA = true; }
  if (k & 0x200) { if (stickMode == 0) buttons[1] |= 0x80; else buttons[1] |= 0x40; keyL = true; }
  if (k & 0x100) {
    if (!settings.cpadUntouch) { if (stickMode == 0) buttons[1] |= 0x40; else buttons[1] |= 0x80; }
    keyR = true;
  }
  if (select) { if (!(settings.startKeys == 1 && (up || down || leftKey || rightKey))) buttons[1] |= 0x20; }
  if (start) { if (!(settings.startKeys == 1 && (up || down || leftKey || rightKey))) buttons[1] |= 0x10; }
  if (settings.startKeys == 1) {
    if (start) {
      if (up) buttons[2] |= 0x80;
      if (down) buttons[2] |= 0x40;
      if (leftKey) buttons[2] |= 0x20;
      if (rightKey) buttons[2] |= 0x10;
    }
    if (select) {
      if (up) buttons[2] |= 8;
      if (down) buttons[2] |= 4;
      if (leftKey) buttons[2] |= 2;
      if (rightKey) buttons[2] |= 1;
    }
  }
  if (l) { if (stickMode == 0) buttons[1] |= 8; else buttons[1] |= 4; }
  if (r) { if (stickMode == 0) buttons[1] |= 4; else buttons[1] |= 8; }
  changed = false;
  for (int i = 0; i < 4; i++) if (sent[i] != buttons[i]) { changed = true; sent[i] = buttons[i]; }
  if ((TICK1 && !rec[0]->playing && !rec[1]->playing) || changed) {
    btnPkt[0] = 'a';
    memcpy(btnPkt + 1, buttons, 4);
    btnPkt[5] = 0;
    if (extraButton == 1) btnPkt[4] = 1; else if (extraButton == 2) btnPkt[4] = 2;
    for (int i = 0; i < 2; i++) { rec[i]->changed = true; (void *&)rec[i]->input = btnPkt; }
    net->send(btnPkt, 5, slot);
    if (changed) {
      if (blink) { activity->color = 0x3e0; activity->draw(); blink = false; }
      else { activity->color = 0x7fff; activity->draw(); blink = true; }
    }
  }
  if (settings.cpadOff == 0 && settings.cpadUse == 1) {
    StickPos &d = cpadNow;
    d.ky = 0; d.kx = 0;
    KEYSTICK(padUp, padDown, padLeft, padRight, 0x9c, 0x6e)
    blinkStick1 = false;
    if (d.kx != cpadSent.kx || d.ky != cpadSent.ky) blinkStick1 = true;
    if (blinkStick1 || TICK1) {
      if (settings.cpadUntouch == 1) { if (!keyR) sendStick1(d.kx, d.ky, crossAsPad, false); else sendStick1(0, 0, crossAsPad, true); }
      else sendStick1(d.kx, d.ky, crossAsPad, false);
    }
    cpadSent.kx = d.kx; cpadSent.ky = d.ky;
  }
  if (settings.cstickUse == 1 && !settings.cstickOff) {
    StickPos &d = cstickNow;
    d.ky = 0; d.kx = 0;
    if (settings.cstickSpeed == 1) { KEYSTICK(keyX, keyB, keyY, keyA, 0x37, 0x27) }
    else if (settings.cstickSpeed == 2) { KEYSTICK(keyX, keyB, keyY, keyA, 0x55, 0x3c) }
    else { KEYSTICK(keyX, keyB, keyY, keyA, 0x9c, 0x6e) }
    blinkStick2 = false;
    if (d.kx != cstickSent.kx) blinkStick2 = true; else if (d.ky != cstickSent.ky) blinkStick2 = true;
    if (blinkStick2 || TICK1) {
      if (!settings.cstickRotate) sendStick2(d.kx, d.ky);
      else sendStick2(-d.ky, d.kx);
    }
    cstickSent.kx = d.kx; cstickSent.ky = d.ky;
  }
  StickPos &m = mouseNow;
  if (settings.mouse) {
    m.y = 0; m.x = 0;
    if (settings.mouse == 9) {
      if (stickMode == 0) { m.y = cstickNow.y; m.x = cstickNow.x; }
      else {
        m.y = cpadNow.y; m.x = cpadNow.x;
        if (m.y > -11 && m.y < 11) m.y = 0;
        if (m.x > -11 && m.x < 11) m.x = 0;
      }
    }
    else if (settings.mouse == 7 || settings.mouse == 8) {
      if (!(settings.mouse == 8 && keyR)) {
        if (angleX > 90) { angleX = (angleX - 90) * 0.1f; if (angleX > 150) m.y = -150; else m.y = -angleX; }
        else if (angleX < 40) { angleX = (40 - angleX) * 0.1f; if (angleX > 150) m.y = 150; else m.y = angleX; }
        if (angleZ > 20) { angleZ = (angleZ - 20) * 0.1f; if (angleZ > 150) m.x = -150; else m.x = -angleZ; }
        else if (angleZ < -10) { angleZ = -angleZ * 0.1f; if (angleZ > 150) m.x = 150; else m.x = angleZ; }
        if (stickMode) m.x = -m.x;
      }
    }
    else if (settings.mouse == 1 && !keyL && !keyR) { MOUSE(0x37, 0x27) }
    else if (settings.mouse == 2 && !keyL && !keyR) { MOUSE(0x55, 0x3c) }
    else if (settings.mouse == 3 && !keyL && !keyR) { MOUSE(0x9c, 0x6e) }
  }
  mouseMoved = false;
  if (mouseSent.x != m.x || mouseSent.y != m.y) mouseMoved = true;
  if (settings.mouse && (TICK1 || mouseMoved)) { if (settings.mouse == 7 || settings.mouse == 8) sendMouse(m.x, m.y, 1); else sendMouse(m.x, m.y, 0); }
  mouseSent.x = m.x; mouseSent.y = m.y;
}
#undef TICK1
#undef KEYSTICK
#undef MOUSE
#undef KEYSET

inline void AskBox::hide()
{
  answer = -1;
  lastAnswer = -1;
  visible = false;
  eraseBox();
  gesture = -1;
}
// starts recording
inline void Rec::record()
{
  if (recording < 1) {
    if (remote < 1) {
      fp = fopen(file, "wb");
      if (!fp) return;                     // no card, or it is full
      recording = true;
      frame = 0;
      label->color = 0x1f;
    }
    else {
      recording = true;
      cmd[0] = 'c'; cmd[1] = '0'; cmd[2] = '0';
      cmd[3] = 0;
      if (net->connected[0]) {
        ::send(net->tcp[0], cmd, 3, 0);
        ::send(net->tcp[0], "\n", 1, 0);
      }
    }
  }
}
inline void Net::close(int slot)
{
  if (slot == 9) {
    for (int i = 0; i < 4; i++) if (connected[i]) close(i);
    return;
  }
  if (!connected[slot]) return;
  shutdown(tcp[slot], 0);
  closesocket(tcp[slot]);
  closesocket(udp[slot]);
  connected[slot] = false;
}
inline void JoypadPage::releaseButtons()
{
  btnPkt[0] = 'a';
  btnPkt[1] = 0; btnPkt[2] = 0; btnPkt[3] = 0; btnPkt[4] = 0; btnPkt[5] = 0;
  net->send(btnPkt, 5, slot);
}
inline void JoypadPage::useServer(int slot, char *name)
{
  this->slot = slot;
  slotText->putText(name);
  slotText->draw();
}
inline void JoypadPage::saveAndShow() { saveSettings(); showSettings(); }
inline void JoypadPage::tapMouseBar(u8 speed)
{
  if (settings.mouse != speed) { settings.mouse = speed; settings.cstickUse = 0; }
  else { settings.mouse = 0; mouseWaits = false; }
}
inline bool barTouched(AskBox *q) { return q->visible && gesture != -1; }
// what was tapped in the question's box
inline void AskBox::touchBars()
{
  if (barTouched(this)) {
    if ((tileY == by1 - 1 || tileY == by1) && tileX <= bx1 && tileX >= bx1 - 5) { answer = 0; lastAnswer = 0; }
    else if ((tileY == by1 - 1 || tileY == by1) && tileX < bx1 - 6 && tileX >= bx1 - 10) { answer = 1; lastAnswer = 1; }
    gesture = -1;
  }
}
inline void JoypadPage::answerQuestion()
{
  AskBox *q = ask;
  q->touchBars();
  if (q->answer == 1) if (rec[askSlot]->recording < 1) rec[askSlot]->record();
}
// the joypad page's input
inline void JoypadPage::handleJoypad()
{
  if (visible) {
    answerQuestion();
    if (ask->answer != -1) {
      ask->hide();
      if (visible) {
        mouse->show();
        recBar[0]->show();
        recText[0]->show();
        recBar[1]->show();
        recText[1]->show();
        slotText->show();
        url->show();
        menu->show();
      }
    }

  if (menu->visible) menu->tapIcons();
  recIcon = menu->take();
  if (recIcon == 0) back->goHome();
  else if (recIcon == 1) connectServer(url->buf);
  else if (recIcon == 2) {
    releaseButtons();
    sendStick1(0, 0, crossAsPad, 0);
    sendStick2(0, 0);
    sendMouse(0, 0, 0);
    net->close(slot);
    mouse->hide();
    showRecorders(false);
    cpad->hide();
    cstick->hide();
    rec[0]->stopRecord(); rec[0]->stopPlay();
    rec[1]->stopRecord(); rec[1]->stopPlay();
    keys->show();
    keys->drawKeyboard();
    sendNeutral();
    showSettings();
  }
  else if (recIcon == 3) {
    settings.rate++;
    if (settings.rate > 5) settings.rate = 5;
    applyRate();
    saveSettings();
    showSettings();
  }
  else if (recIcon == 4) {
    settings.rate--;
    if (settings.rate == 0) settings.rate = 1;
    applyRate();
    saveSettings();
    showSettings();
  }
  else if (recIcon == 5) {
    stickMode++;
    if (stickMode > 2) stickMode = 0;
    showSettings();
  }
  else if (recIcon == 6) {
    if (!settings.cpadKeys) { settings.cpadOff = true; settings.cpadKeys = 1; }
    else settings.cpadKeys = 0;
    showSettings();
    saveSettings();
  }

  if (cpad->visible) cpad->tapIcons();
  recIcon = cpad->take();
  if (recIcon == 0) {
    releaseButtons();
    sendStick1(0, 0, 0, 0);
    if (!settings.cpadOff) { settings.cpadOff = true; saveAndShow(); }
    else { settings.cpadKeys = 0; settings.cpadOff = false; saveAndShow(); }
  }
  else if (recIcon == 1) {
    if (settings.cpadUse == 0) { settings.cpadAccel = 0; settings.cpadUse = 1; saveAndShow(); }
    else { settings.cpadAccel = 0; settings.cpadUse = 0; saveAndShow(); }
  }

  if (cstick->visible) cstick->tapIcons();
  recIcon = cstick->take();
  if (recIcon == 0) {
    sendStick2(0, 0);
    if (!settings.cstickOff) { settings.cstickOff = true; saveAndShow(); }
    else {
      settings.cstickOff = false;
      if (settings.mouse == 9) settings.mouse = 0;
      saveAndShow();
    }
  }
  else if (recIcon == 1) {
    if (settings.cstickRotate == 0) { settings.cstickRotate = 1; saveAndShow(); }
    else { settings.cstickRotate = 0; saveAndShow(); }
  }
  else if (recIcon == 2) {
    if (settings.cstickUse == 0 || (settings.cstickUse == 1 && settings.cstickSpeed == 1) || (settings.cstickUse == 1 && settings.cstickSpeed == 2)) {
      settings.cstickUse = 1;
      settings.cstickSpeed = 3;
      if (settings.mouse >= 1 && settings.mouse <= 3) settings.mouse = 0;
      saveAndShow();
    }
    else { settings.cstickUse = 0; saveAndShow(); }
  }
  else if (recIcon == 3) {
    if (settings.cstickUse == 0 || (settings.cstickUse == 1 && settings.cstickSpeed == 1) || (settings.cstickUse == 1 && settings.cstickSpeed == 3)) {
      settings.cstickUse = 1;
      settings.cstickSpeed = 2;
      if (settings.mouse >= 1 && settings.mouse <= 3) settings.mouse = 0;
      saveAndShow();
    }
    else { settings.cstickUse = 0; saveAndShow(); }
  }
  else if (recIcon == 4) {
    if (settings.cstickUse == 0 || (settings.cstickUse == 1 && settings.cstickSpeed == 2) || (settings.cstickUse == 1 && settings.cstickSpeed == 3)) {
      settings.cstickUse = 1;
      settings.cstickSpeed = 1;
      if (settings.mouse >= 1 && settings.mouse <= 3) settings.mouse = 0;
      saveAndShow();
    }
    else { settings.cstickUse = 0; saveAndShow(); }
  }
  else if (recIcon == 5) {
    if (settings.cstickUse == 0) { settings.cstickUse = 2; saveAndShow(); }
    else { settings.cstickUse = 0; saveAndShow(); }
  }

  if (servers->visible) servers->tapIcons();
  recIcon = servers->take();
  if (recIcon == 0) {
    useServer(0, "i:p[1]");
    url->putText(settings.url0);
    showControls();
  }
  else if (recIcon == 1) {
    useServer(1, "i:p[2]");
    url->putText(settings.url1);
    showControls();
  }
  else if (recIcon == 2) {
    useServer(2, "i:p[3]");
    url->putText(settings.url2);
    showControls();
  }
  else if (recIcon == 3) {
    useServer(3, "i:p[4]");
    url->putText(settings.url3);
    showControls();
  }
  else if (recIcon == 4) {
    useServer(9, "i:p[A]");
    url->putText(" ALL");
  }

  handleRecorder(0);
  handleRecorder(1);
  url->longPressed();
  keys->handleKeys();
  if (keys->take() == 2) connectServer(url->buf);

  left = false;
  right = false;
  if (mouse->visible) mouse->tapIcons();
  recIcon = mouse->hover;
  if (recIcon == 0 || recIcon == 1) left = true;
  else if (recIcon == 6 || recIcon == 7) right = true;
  recIcon = mouse->take();
  if (recIcon == 2) { tapMouseBar(3); saveSettings(); showSettings(); }
  else if (recIcon == 3) { tapMouseBar(2); saveSettings(); showSettings(); }
  else if (recIcon == 4) { tapMouseBar(1); saveSettings(); showSettings(); }
  else if (recIcon == 5) {
    if (settings.startKeys == 1) settings.startKeys = 0;
    else settings.startKeys = 1;
    saveSettings();
    showSettings();
  }
  }

  sendInput();
  if (visible) { rec[0]->tick(); rec[1]->tick(); }
}

