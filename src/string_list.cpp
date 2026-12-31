#include "string_list.h"
#include <string.h>
#include <strings.h>
#include "text.h"

static const int MaxItems = 0x7e;
static const uint MaxText = 0x400;

const char *StringList::get(int i)
{
  const char *s = store.text + store.starts[i];
  int n = 0;
  while (s[n] != '\n' && n < 0x80) {
    item[n] = s[n];
    n++;
  }
  item[n] = 0;
  return item;
}

const char *StringList::join(const char *prefix)
{
  *joined = 0;
  for (int i = 0; i < store.count; i++) {
    appendText(joined, 0x400, prefix);
    appendText(joined, 0x400, get(i));
    appendText(joined, 0x400, "\n");
  }
  return joined;
}

void StringList::remove(int i)
{
  int start = store.starts[i];
  char *item = store.text + start;
  char *next = strchr(item, '\n');
  next = next ? next + 1 : item + strlen(item);
  int length = next - item;
  memmove(item, next, strlen(next) + 1);

  store.count--;
  for (int k = i; k < store.count; k++) store.starts[k] = store.starts[k + 1];
  for (int k = 0; k < store.count; k++)
    if (store.starts[k] > start) store.starts[k] -= length;
}

// The texts stand in the order they were added in.
int StringList::oldest()
{
  for (int i = 0; i < store.count; i++)
    if (store.starts[i] == 0) return i;
  return -1;
}

void StringList::add(const char *word)
{
  bool known = false;
  if (store.count >= MaxItems) {
    for (int i = 0; i < store.count && !found; i++)
      if (strcasecmp(word, get(i)) == 0) known = true;
    if (!known) {
      int i = oldest();
      if (i != -1) remove(i);
    }
  }
  bool fits = strlen(store.text) + strlen(word) <= MaxText && store.count < MaxItems;
  if ((!fits || !*word) && !known) return;

  int place = 0, i;
  found = false;
  for (i = 0; i < store.count && !found; i++) {
    int order = strcasecmp(word, get(i));
    if (order > 0) place = i + 1;
    else if (order == 0) found = true;
  }
  if (found) {
    if (!moveUp) return;
    place = i - 1;
    remove(place);
    found = false;
  }
  if (newestFirst) place = 0;

  int start = strlen(store.text);
  appendText(store.text, MaxText, word);
  appendText(store.text, MaxText, "\n");
  store.count++;
  for (int k = store.count; k > place; k--) store.starts[k] = store.starts[k - 1];
  store.starts[place] = start;
}
