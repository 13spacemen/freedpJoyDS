

// the joypad page
inline JoypadPage::JoypadPage(u8 x0, u8 x1, u8 y0, u8 y1) : Widget(x0, x1, y0, y1)
{
  unusedB = false;
  unusedA = false;
  tapA = false;
  tapB = false;
  tapX = false;
  tapY = false;
  stickMode = 0;
  accelX = 0;
  accelY = 0;
  accelZ = 0;
  angleX = 0;
  angleY = 0;
  angleZ = 0;
  slot = 0;
  unusedC = false;
  unusedD = false;
  unusedE = false;
  unusedF = false;
  buttons[0] = 0;
  sent[0] = 0;
  buttons[1] = 0;
  sent[1] = 0;

  menu = new IconBar(0, 31, 0, 1, 32, 32);
  mouse = new IconBar(0, 31, 6, 7, 32, 32);
  cpad = new IconBar(0, 31, 8, 9, 32, 32);
  cstick = new IconBar(8, 31, 8, 9, 32, 32);
  recBar[0] = new IconBar(1, 8, 10, 11, 32, 32);
  recText[0] = new Label(9, 15, 11, 11);
  recText[1] = new Label(24, 30, 11, 11);
  recBar[1] = new IconBar(16, 23, 10, 11, 32, 32);
  log = new Label(0, 31, 1, 8);
  log->useTop();
  unusedLabel = new Label(0, 31, 2, 11);
  slotText = new Label(0, 5, 2, 3);
  url = new Label(6, 31, 2, 3);
  servers = new IconBar(12, 31, 4, 5, 32, 32);
  info = new Label(0, 31, 9, 10);
  info->useTop();
  networkStatus = new Label(0, 29, 11, 11);
  networkStatus->useTop();
  activity = new Label(30, 31, 11, 11);
  activity->useTop();
  keys = new KeyPad(0, 31, 7, 11);
  keys->field = url;

  menu->add(homeBitmap);
  menu->add(connectBitmap);
  menu->add(disconnectBitmap);
  menu->add(responseUpBitmap);
  menu->add(responseDownBitmap);
  servers->add(server1Bitmap);
  servers->add(server2Bitmap);
  servers->add(server3Bitmap);
  servers->add(server4Bitmap);
  servers->add(serverAllBitmap);
  mouse->add(buttonLBitmap);
  mouse->add(button2Bitmap);
  mouse->add(mouse3Bitmap);
  mouse->add(mouse2Bitmap);
  mouse->add(mouse1Bitmap);
  mouse->add(digitKeysBitmap);
  mouse->add(buttonRBitmap);
  mouse->add(button2Bitmap);
  mouse->lineColor = 0;
  cpad->add(cpadOnOffBitmap);
  cpad->add(cpadKeysBitmap);
  cpad->lineColor = 0;
  cstick->add(cstickOnOffBitmap);
  cstick->add(cstickRotateBitmap);
  cstick->add(cstick3Bitmap);
  cstick->add(cstick2Bitmap);
  cstick->add(cstick1Bitmap);
  cstick->lineColor = 0;
  recBar[0]->add(stopBitmap);
  recBar[0]->add(playBitmap);
  recBar[1]->add(stopBitmap);
  recBar[1]->add(playBitmap);

  net = new Net;
  slotText->putText("i:p[1]");
  slotText->yOff = 8;
  url->yOff = 8;
  url->tx0++;
  url->ty1--;
  url->setColors(0, 0x77bd);
  url->addSelection();
  url->setEditable();
  url->caretOffset = 3;
  url->fromOrigin = true;
  url->putText(settings.url0);
  net->status = networkStatus;
  host = 0;
  path = 0;
  applyRate();
  rec[0] = new Rec("1", net, activity, recText[0]);
  rec[1] = new Rec("2", net, activity, recText[1]);
  ask = new AskBox(this);
}

// the reader page
inline ReaderPage::ReaderPage(u8 x0, u8 x1, u8 y0, u8 y1) : Widget(x0, x1, y0, y1)
{
  word1 = newText(0x20);
  word2 = newText(0x20);
  word3 = newText(0x20);
  lineWord = newText(0x20);
  word = newText(0x80);
  lastWord = newText(0x80);
  selected = newText(0x200);
  icon = 0xff;
  *word1 = 0;
  *word2 = 0;
  *word3 = 0;
  *word = 0;
  *lineWord = 0;
  *lastWord = 0;
  *selected = 0;

  menu = new IconBar(0, 27, 0, 1, 32, 32);
  readBar = new IconBar(28, 31, 0, 1, 32, 32);
  browser = new FileBrowser(0, 31, 3, 11);
  view = new TextView(0, 31, 3, 11);
  phrases = new WordList(0, 15, 4, 11);
  words = new WordList(16, 31, 4, 11);
  passedTitle = new Label(0, 31, 3, 3);
  passedText = new Label(0, 31, 4, 11);
  wordBar = new IconBar(12, 31, 2, 2, 32, 16);
  title = new Label(0, 31, 0, 0);
  title->useTop();
  meaning = new Label(0, 31, 1, 10);
  meaning->useTop();
  fileName = new Label(0, 19, 11, 11);
  fileName->useTop();

  menu->frameColor = 0x7fff;
  wordBar->frameColor = 0x7fff;
  readBar->frameColor = 0x7fff;
  view->addScrollBar();
  view->addSelection();
  passedTitle->setColors(0, 0x77bd);
  phrases->addScrollBar();
  phrases->load(settings.phrases);
  phrases->words->moveUp = true;
  words->addScrollBar();
  words->load(settings.words);
  passedText->addScrollBar();
  if (passedText->hasScrollBar) passedText->scrollBar->canHold = true;
  passedText->addSelection();
  meaning->styled = true;
  title->setColors(0, 0x77bd);
  title->putText("");
  fileName->setColors(0, 0x77bd);

  menu->add(homeBitmap);
  menu->add(folderBitmap);
  menu->add(split12Bitmap);
  menu->add(split13Bitmap);
  menu->add(split123Bitmap);
  menu->add(textToDictionaryBitmap);
  menu->add(historyBitmap);
  readBar->setPicture(fileBitmap);
  wordBar->add(speakerBitmap);
  wordBar->add(wordBackBitmap);
  wordBar->add(wordForwardBitmap);
  wordBar->add(lineUpBitmap);
  wordBar->add(lineDownBitmap);
  full[0] = false;
  full[1] = false;
  showsDictionary = false;
  showsHistory = false;
  openLast = true;
  openAtStart = false;
}

// the dictionary page
inline DictionaryPage::DictionaryPage(u8 x0, u8 x1, u8 y0, u8 y1) : Widget(x0, x1, y0, y1)
{
  lastWord = newText(0x100);
  *lastWord = 0;
  lastPicked = newText(0x100);
  *lastPicked = 0;

  menu = new IconBar(0, 3, 0, 1, 32, 32);
  history = new WordList(0, 15, 2, 6);
  matches = new WordList(16, 31, 2, 6);
  lowerBar = new IconBar(20, 31, 1, 1, 32, 16);
  upperBar = new IconBar(20, 31, 0, 0, 32, 16);
  input = new Label(4, 19, 0, 1);
  meaning = new Label(0, 31, 0, 11);
  keys = new KeyPad(0, 31, 7, 11);
  meaning->useTop();

  menu->frameColor = 0x7fff;
  upperBar->frameColor = 0x7fff;
  lowerBar->frameColor = 0x7fff;
  input->yOff = 8;
  input->tx0++;
  input->ty1--;
  input->setColors(0, 0x77bd);
  input->addSelection();
  input->setEditable();
  input->caretOffset = 1;
  input->fromOrigin = true;
  meaning->styled = true;
  history->addScrollBar();
  memcpy(history->words->store, &settings.words, sizeof(StringStore));
  history->words->newestFirst = true;
  history->words->moveUp = true;
  history->styled = true;
  matches->addScrollBar();
  matches->styled = true;
  keys->field = input;

  menu->add(homeBitmap);
  upperBar->add(wordBackBitmap);
  upperBar->add(wordForwardBitmap);
  upperBar->add(lineUpBitmap);
  lowerBar->add(eTextBitmap);
  lowerBar->add(speakerBitmap);
  lowerBar->add(lineDownBitmap);
  keysHidden = false;
  startAnew = false;
  passText = true;
}

// the main screen: reads the settings and builds the pages
inline MainScreen::MainScreen() : Widget(0, 31, 0, 22)
{
  if (!opendir("/edicpop")) mkdir("/edicpop", 0770);
  FILE *f = fopen("/edicpop/edicpop.ini", "rb");
  if (f) {
    fread(&settings, 1, sizeof settings, f);
    fclose(f);
  }
  if (settings.rate < 1 || settings.rate > 5) settings.rate = 5;
  dictionary->mode = settings.dictMode < 4 ? settings.dictMode : 0;

  bx1 = 31;
  bar = new IconBar(4, 31, 0, 1, 32, 32);
  title = new Label(0, 31, 2, 4);
  icons = new PageIcons(0, 31, 5, 8);
  about = new Label(0, 31, 9, 11);
  log = new Label(0, 31, 0, 11);
  log->useTop();
  readerPage = new ReaderPage(0, 31, 0, 11);
  dictionaryPage = new DictionaryPage(0, 31, 0, 11);
  joypadPage = new JoypadPage(0, 31, 0, 11);

  color = 0;
  bar->frameColor = 0x7fff;
  icons->frameColor = 0x7fff;
  title->putText("         edicpop 0.7.4\n    facebook.com/edicpop.seaeab\n       edicpop.blogspot.com");
  log->putText(dictionary->log);
  log->fg = log->plainFg = 0;
  about->addScrollBar();
  ask = new AskBox(this);
  bar->add(aboutBitmap);
  bar->add(barsBitmap);
  bar->add(barsBitmap);
  bar->add(barsBitmap);
  bar->add(clearHistoryBitmap);
  bar->add(barsBitmap);
  bar->add(exitBitmap);
  readerPage->owner = this;
  dictionaryPage->owner = this;
  joypadPage->back = this;
  page = 0;
  if (inEnglish) about->putText("edicpop\n- This program helps to find the meaning of words.Nds no words attached. Need to be loaded from https://www.dropbox.com/sh/y67mm1ehvxo3zwm/H_GPtW7_a3.\n- keep history of the words.\n- can pronounce words (english and thai) from ogg files (lexitron)\n\neTXT - The program reads a text file format ascii file (English or Thailand), then touch on it to show the meaning.\n - can mix words from the current word.\n - can mark the desired text (with touch hold and drag). And this text can be sent to edic search word with all.\n - use ogg files pronounce the words which is determined the sentence by the available words.\n\neDIC - Dictionary program.\n - can find the next word.\n - meaning (message) can be sent to etxt finding the meaning again.\n\ninstalling\nWORDS\nsdcard must create edicpop folder from root folder\nin this folder must have lexitron-et-2.0.dict, lexitron-et-2.0.idx, lexitron-te-2.0.dict, lexitron-te-2.0.idx  as for edicpop.nds can keep anywhere.\n\nPRONOUNCES\n- create /edicpop/sound/ and then\n- [english] copy LexEnglishOGG_a to _z  to this folder.\n- [thai] copy LexThaiOGG_1 to _11  to this folder.\n\nNDS for test\n- ndsl , r4 , no extended ram\n\nhistory\nedicpopDS 0.5.7\n- 20/12/13\nedicpopDS 0.5.4\n- 29/09/13\nedicpopDS 0.5\n- 30/08/13\nedicpopDS 0.4.2\n- 12 june 2013\nedicpopDS 0.4\n- 30 july 2013\nedicpopDS 0.3\n- 24 april 2012\nedicpopDS 0.2.2\n- 18 december 2011\nedicpopDS 0.2.1\n- 12 december 2011\nedicpop nds 0.2\n- 01 december 2011\nedicpop nds 0.1\n- 29 october 2011\nstart day\n- 05 october 2011\n\n******************************\nto mae PA and pa TONG\nby KEE...\n******************************");
}
