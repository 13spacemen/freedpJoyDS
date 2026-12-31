#include "file_browser.h"
#include <algorithm>
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include "input.h"
#include "text.h"

FileBrowser::FileBrowser(u8 x0, u8 x1, u8 y0, u8 y1) : Widget(x0, x1, y0, y1)
{
  int middle = y0 + (y1 - y0) / 2;
  directoryList = new WordList(x0, x1, y0, middle - 1);
  fileList = new WordList(x0, x1, middle, y1);
  askBox = new AskBox;

  copyString(directory, 0x100, settings.dir);
  DIR *dir = opendir(directory);
  if (dir) closedir(dir);
  else strcpy(directory, "/");
  listDirectory();
}

void FileBrowser::show()
{
  visible = true;
  directoryList->show();
  fileList->show();
  askBox->close();
  redraw();
}

void FileBrowser::hide()
{
  directoryList->hide();
  fileList->hide();
  askBox->close();
  Widget::hide();
}

void FileBrowser::redraw()
{
  if (!visible) return;
  directoryList->colorLines();
  fileList->colorLines();
}

void FileBrowser::openDirectory(const char *name)
{
  strcpy(directory, name);
  listDirectory();
}

void FileBrowser::listDirectory()
{
  DIR *dir = opendir(directory);
  if (!dir) {
    puts("opendir() failure; terminating");
    strcpy(message, "can't open-");
    appendText(message, 0x100, directory);
    goUp();
    return;
  }
  strcpy(message, directory);
  directoryList->words.clear();
  fileList->words.clear();
  while (dirent *entry = readdir(dir)) {
    const char *name = entry->d_name;
    if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) continue;
    if (entry->d_type == DT_REG) fileList->words.add(name);
    else directoryList->words.add(name);
  }
  closedir(dir);
  directoryList->putText("..\n");
  directoryList->print(directoryList->words.join("\1\1"));
  fileList->putText("");
  fileList->print(fileList->words.join("\1\2"));
}

// "/texts/more/" becomes "/texts/", and "texts/" becomes "/"
void FileBrowser::goUp()
{
  int end = strlen(directory) - 1;
  if (end <= 0) return;
  directory[end] = 0;
  char *slash = strrchr(directory, '/');
  if (slash) slash[1] = 0;
  else strcpy(directory, "/");
}

void FileBrowser::enterDirectory()
{
  bool up = strcmp(directoryList->picked, "..") == 0;
  char last[0x101];          // the directory that is left, without the "/" at its end
  strcpy(last, directory);
  if (*last) last[strlen(last) - 1] = 0;
  if (up) goUp();
  else {
    appendText(directory, 0x100, directoryList->picked);
    appendText(directory, 0x100, "/");
  }
  *directoryList->picked = 0;
  listDirectory();
  copyString(settings.dir, 0x80, directory);
  if (up) {
    const char *slash = strrchr(last, '/');
    directoryList->scrollToLine(slash ? slash + 1 : last);
  }
  redraw();
}

void FileBrowser::askForFile()
{
  strcpy(fileName, fileList->picked);
  *fileList->picked = 0;
  char question[0x101] = "open ";
  appendText(question, 0x100, fileName);
  appendText(question, 0x100, " ?");
  askBox->ask(question);
}

void FileBrowser::handlePen()
{
  if (!visible || gesture == NoGesture) return;

  directoryList->handlePen();
  if (*directoryList->picked) {
    enterDirectory();
    askBox->visible = false;
  }
  if (!askBox->visible) {
    fileList->handlePen();
    if (*fileList->picked) askForFile();
  }

  askBox->handlePen();
  if (askBox->answer == AskBox::None) return;
  if (askBox->answer == AskBox::Ok) {
    snprintf(path, sizeof path, "%s%s", directory, fileName);
    copyString(settings.file, 0xff, fileName);
  }
  askBox->close();
  gesture = NoGesture;
  redraw();
}
