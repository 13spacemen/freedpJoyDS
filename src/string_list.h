#pragma once
#include "functions.h"

// A list of short texts: files, directories, words.
struct StringList {
  short order;               // how the text to add compares with the item (addWord)
  bool found;
  char unusedBytes1[9];
  bool moveUp;               // a word that is there already goes to its place anew
  char *item;                // the one read last
  bool newestFirst;          // or in alphabetical order
  StringStore *store;
  char *joined;              // the items as one text
  StringList() { item = new char[0x400]; joined = new char[0x400]; store = new StringStore; store->count = 0; store->text[0] = 0; newestFirst = false; moveUp = false; }
  void clear() { store->used = 0; store->count = 0; store->text[0] = 0; *joined = 0; }
  char *get(int i)
  {
    int pos = store->starts[i];
    int j = 0;
    while (store->text[pos] != '\n' && j < 0x80) { item[j] = store->text[pos]; pos++; j++; }
    item[j] = 0;
    return item;
  }
  char *join()
  {
    *joined = 0;
    for (int i = 0; i < store->count; i++) {
      get(i);
      appendText(joined, 0x400, item);
      appendText(joined, 0x400, "\n");
    }
    return joined;
  }
  char *join(const char *prefix)
  {
    *joined = 0;
    for (int i = 0; i < store->count; i++) {
      get(i);
      appendText(joined, 0x400, prefix);
      appendText(joined, 0x400, item);
      appendText(joined, 0x400, "\n");
    }
    return joined;
  }
  void remove(int i)
  {
    int from = store->starts[i];
    int end = from;
    while (store->text[end] != '\n' && end < 0x400 && store->text[end] != '\n') end++;  // STAND-IN: the third test
    int len = end - from + 1;
    int j = end + 1, o = from;
    while (j < 0x400 && j < ::strlen(store->text)) { store->text[o] = store->text[j]; j++; o++; }
    store->text[o] = 0;
    for (int k = i; k < store->count - 1; k++) store->starts[k] = store->starts[k + 1];
    store->count--;
    for (int k = 0; k < store->count; k++) if (store->starts[k] > from) store->starts[k] -= len;
  }
  int freeSlot()
  {
    int k = -1;
    int i = 0;
    while (i < store->count && k == -1) { if (store->starts[i] == 0) k = i; i++; }
    return k;
  }
    __attribute__((noinline)) inline void addWord(const char *word);
};
