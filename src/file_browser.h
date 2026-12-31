// The files and directories of a directory, in two lists.
#pragma once
#include "ask_box.h"
#include "word_list.h"

class FileBrowser : public Widget {
public:
  FileBrowser(u8 x0, u8 x1, u8 y0, u8 y1);

  char path[0x201] = {};     // the file to open, "": none was chosen
  char fileName[0x101] = {}; // its name
  char message[0x101] = {};  // the directory's name or an error, to be shown

  void show();
  void hide();
  void redraw();
  void openDirectory(const char *name);
  void handlePen();

private:
  char directory[0x101] = {};  // ends with a "/"
  WordList *directoryList, *fileList;
  AskBox *askBox;

  void listDirectory();
  void goUp();
  void enterDirectory();
  void askForFile();
};
