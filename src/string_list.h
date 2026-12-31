// A list of short texts: files, directories, words.
#pragma once
#include "settings.h"

class StringList {
public:
  StringStore store = {};
  bool newestFirst = false;  // or in alphabetical order
  bool moveUp = false;       // a word that is already in the list goes to its new place

  void add(const char *word);
  void clear() { store.clear(); }
  const char *join(const char *prefix = "");   // all items as one text, a line each

private:
  char item[0x81] = {};      // the one read last
  char joined[0x401] = {};
  bool found = false;

  const char *get(int i);
  void remove(int i);
  int oldest();
};
