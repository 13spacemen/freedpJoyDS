

// loads the index of a dictionary: its words and where each starts
inline void Dictionary::readIndex(FILE *&f_, char *&buf_, uint size, int *&starts_, uint n)
{
  int *starts = starts_;
  FILE *f = f_;
  char *buf = buf_;
  count = 0;
  if (f) {
    fseek(f, 0, SEEK_SET);
    fread(buf, 1, size, f);
    starts[count] = 0;
    for (uint i = 0; i < size; i++) {
      if (count >= n) break;
      if (buf[i] == 0) {       // word, NUL, offset and size (4 bytes each)
        i += 9;
        count++;
        if (count < n) starts[count] = i;
      }
    }
  }
}
inline void Dictionary::logNumber(const char *format, int n)
{
  *line = 0;
  sprintf(line, format, n);
  appendLog_ool(log, line);
}
inline void Dictionary::loadIndex(const char *name, FILE **pf, uint size, int **pstarts, char **pbuf, uint n)
{
  FILE *&f = *pf;
  int *&starts = *pstarts;
  char *&buf = *pbuf;

  strncpy(line, "/edicpop/", 0x100);
  appendText_ool(line, 0x100, name);
  f = fopen(line, "rb");
  if (f) {
    starts = new int[n];
    appendLog_ool(log, "\n");
    appendLog_ool(log, name);
    log[strlen(log) - 4] = 0;
    buf = new char[size];
    readIndex(f, buf, size, starts, n);
    appendLog_ool(log, "\n   idx [/]");
    sprintf(line, " %dwords", count);
    appendLog_ool(log, line);
    logNumber(" (%db)", starts[n - 1]);
  }
  else appendLog_ool(log, "\n [X]");
}

// opens a dictionary's text and notes its size
inline void Dictionary::openDictionary(const char *name, FILE **f, int *size)
{
  strncpy(line, "/edicpop/", 0x100);
  appendLog_ool(line, name);
  *f = fopen(line, "rb");
  appendLog_ool(log, "\n   dict");
  if (*f) {
    fseek(*f, 0, SEEK_END);
    *(long *)size = ftell(*f);
    appendLog_ool(log, " [/]");
  }
  else appendLog_ool(log, " [X]");
}

// the same for a gzipped one
inline void Dictionary::openZipped(const char *name, gzFile *f)
{
  strncpy(line, "/edicpop/", 0x100);
  appendText_ool(line, 0x100, name);
  *f = gzopen(line, "rb");
  appendLog_ool(log, "  dict.dz");
  if (*f) appendLog_ool(log, " [/]");
  else appendLog_ool(log, " [X]");
}

NO_BODY inline void Dictionary::logCredits()
{
  if (inEnglish) appendLog_ool(log, "\nThis word list is created by the adaptation of LEXiTRON? developed by NECTEC http://www.nectec.or.th\n");
  else appendLog_ool(log, "\n\357\277\275\357\277\275\324\265\357\277\275\321\263\357\277\275\357\277\275\357\277\275\357\277\275\357\277\275\357\277\275\357\277\275\322\247\357\277\275\357\277\275\303\244\357\277\275\357\277\275\357\277\275\357\277\275\302\264\321\264\357\277\275\305\247\357\277\275\322\250\322\241\357\277\275\357\277\275\357\277\275\322\271\330\241\357\277\275\357\277\275\357\277\275\357\277\275\347\241\253\324\265\357\277\275\315\271\357\277\275\357\277\275\350\247\276\321\262\357\277\275\357\277\275\357\277\275\357\277\275\357\277\275\331\271\357\277\275\357\277\275\340\267\244\357\277\275\357\277\275\357\277\275\357\277\275\357\277\275\357\277\275\357\277\275\357\277\275\357\277\275\347\241\267\357\277\275\315\271\324\241\357\277\275\357\277\275\357\277\275\357\277\275\320\244\357\277\275\357\277\275\357\277\275\357\277\275\357\277\275\357\277\275\357\277\275\357\277\275\357\277\275\357\277\275\357\277\275\350\247\252\322\265\357\277\275");
}
// opens the dictionary that comes with the program
inline void DsDictionary::openAll()
{
  appendLog(log, "/edicpop/");
  appendLog_ool(log, "\ncan only use lexitron-et !!!");
  appendLog(log, "\n=========== words ============");
  loadIndex("lexitron-et-2.0.idx", &lexitronIndex, 0xEE7ED, &index[0], &names[0], 0xCF13);
  openDictionary("lexitron-et-2.0.dict", &lexitron, &lexitronSize);
  logCredits();
}

// opens all dictionaries that are on the card
inline void Dictionary::openAll()
{
  appendLog_ool(log, "/edicpop/");
  appendLog_ool(log, "\n=========== words ============");
  loadIndex("lexitron-et-2.0.idx", &lexitronIndex, 0xEE7ED, &index[0], &names[0], 0xCF13);
  openDictionary("lexitron-et-2.0.dict", &lexitron, &lexitronSize);
  loadIndex("lexitron-te-2.0.idx", &thaiIndex, 0x103058, &index[1], &names[1], 0x7E6C);
  openDictionary("lexitron-te-2.0.dict", &thai, &thaiSize);
  loadIndex("dictd_www.dict.org_wn.idx", &wordnetIndex, 0x2E6F15, &index[3], &names[3], 0x2481F);
  openDictionary("dictd_www.dict.org_wn.dict", &wordnet, &wordnetSize);
  if (!wordnet) {
    openZipped("dictd_www.dict.org_wn.dict.dz", &wordnetZ);
  }
  loadIndex("dictd_www.dict.org_gcide.idx", &cideIndex, 0x329CD6, &index[2], &names[2], 0x2A88E);
  openDictionary("dictd_www.dict.org_gcide.dict", &cide, &cideSize);
  if (!cide) {
    openZipped("dictd_www.dict.org_gcide.dict.dz", &cideZ);
  }
  appendLog_ool(log, "\n========== sounds ============");
  loadIndex("LexThaiMP3.idx", &thaiSoundIndex, 0xE87B0, &index[4], &names[4], 0x7075);
  openDictionary("LexThaiMP3.dat", &thaiSounds, &thaiSoundsSize);
  loadIndex("LexEnglishMP3.idx", &englishSoundIndex, 0xED859, &index[5], &names[5], 0xCE35);
  openDictionary("LexEnglishMP3.dat", &englishSounds, &englishSoundsSize);
  appendLog_ool(log, "\n==============================");
  logCredits();
}

// reads an index entry, no more than `len` characters of the word
inline void Dictionary::readEntry(int start, u16 len, char *buf) { parse(start, len, buf); }

inline int Dictionary::searchEntry(char *key, int *index, char *buf, int count)
{
  u16 len = strlen(key);
  int hi = count, lo = 0, mid, res = -1;
  do {
    mid = (lo + hi) / 2;
    readEntry(index[mid], len, buf);
    int r = __builtin_strcasecmp(entry.word, key);
    int l = lo, h = hi;
    if (r < 0) l = mid + 1;
    else if (r > 0) h = mid - 1;
    else { res = mid; continue; }
    lo = l;
    hi = h;
    if ((lo > hi || (mid == hi && mid == lo)) && mid != -1) res = -2;
  } while (res == -1);
  return res;
}
inline int Dictionary::firstEntry(char *key, int *index, char *buf, int pos)
{
  readEntry(*(int *)((int)index + pos * 4), strlen(key), buf);
  int j = pos - 1;
  bool more = true;
  while (j >= 0 && more) {
    readEntry(index[j], strlen(key), buf);
    if (__builtin_strcasecmp(entry.word, key) == 0) j--;
    else { j++; more = false; }
  }
  if (j == -1) j = 0;
  return j;
}
inline bool Dictionary::addEntry(int pos, char *buf)
{
  parseEntry(pos, buf);
  if (strlen(joined) + strlen(entry.word) + 1 >= cap) return false;
  list->addWord(entry.word);
  return true;
}
inline void Dictionary::addEntriesFrom(char *key, int *index, char *buf, int count, int j)
{
  readEntry(index[j], strlen(key), buf);
  bool room = true;
  while (__builtin_strcasecmp(entry.word, key) == 0 && j <= count && room) {
    room = addEntry(index[j], buf);
    readEntry(index[j], strlen(key), buf);
    j++;
  }
}
// lists the words that start with a prefix
inline void Dictionary::listWords(char *prefix_, int *index, char *buf, int count)
{
  int pos = searchEntry(prefix_, index, buf, count);
  if (pos < 0) return;
  strncpy(key, entry.word, 0x80);
  addEntriesFrom(prefix_, index, buf, count, firstEntry(prefix_, index, buf, pos));
}

extern "C" char *copyPrefix(char *, const char *, unsigned) __asm__("strncpy");
#define NEVER_AGAIN(x) do { x } while (__builtin_expect(gone_, 0));
#define NEVER_AGAIN8(x) do { x } while (__builtin_expect(gone_, 0) && __builtin_expect(gone_ != 5, 1) && __builtin_expect(gone_ != 6, 1));
#define RAISE_COUNT(loops) { unsigned t; loops if (gone_) asm volatile("" :: "r"(t)); }
// parse() once more, for one call in longestWord: only the count differs
inline void Dictionary::readShortEntry(uint pos, u16 len, char *buf)
{
  *entry.word = 0;
  short n = 0;
  while (buf[pos] != 0) {
    if (n >= 0x80) {
      RAISE_COUNT(NEVER_AGAIN8(NEVER_AGAIN8(t = (unsigned)this >> 4;))) asm volatile("");   // STAND-IN: a count
      break;
    }
    entry.word[n] = buf[pos];
    pos++;
    n++;
  }
  entry.word[n] = 0;
  char *w = entry.word;
  u16 i = 0, o = 0;
  while (i < (u16)n && o < 0x80) {
    unsigned char b = w[i];
    if (b < 0x80) {
      w[o] = b;
    } else if (b == 0xE0) {
      i++;
      int v = w[i] << 8;
      i++;
      v += w[i];
      if (w[i - 1] == 0xB8) v -= 0xB7E0;
      else if (w[i - 1] == 0xB9) v -= 0xB8A0;
      w[o] = v;
    }
    o++;
    i++;
  }
  w[o] = 0;
  entry.word[len] = 0;
}
// the longest word of the dictionary that a text starts with (STAND-IN)
inline int Dictionary::longestWord(char *key, int *index_, char *buf, uint count_, const char *)
{
  uint *index = (uint *)index_;
  int count = (int)count_;
  char word[0x80];
  copyPrefix(word, key, 1);
  word[1] = 0;
  int lo = 0, hi = count;
  int whole = -1;                      // the last entry that is a whole word
  uint res = -1, mid;
  int r;
  bool stop = false;
  do {
    mid = (lo + hi) / 2;
    parse(index[mid], 1, buf);
    r = __builtin_strcasecmp(entry.word, word);
    if (r < 0) lo = mid + 1;
    else if (r > 0) hi = mid - 1;
    else res = mid;
    if (r != gone_) {     // r != 0. STAND-IN: odds. With a plain 0 GCC takes it for even, and jump threading leaves wrong counts behind
      if (lo > hi) { if (mid != -1) stop = true; }
      else if (mid == lo && mid == hi) {
        if (mid != -1) stop = true;
        else asm volatile("" :: "r"(lo + hi));     // STAND-IN: this way out stays a block of its own (its sum is the loop's next one)
      }
    }
    RAISE_COUNT(NEVER_AGAIN8(NEVER_AGAIN(t = (unsigned)this >> 2;)))     // STAND-IN: a count
  } while (res == -1 && !stop);
  int pos = res;
  if (pos > 0) {
    RAISE_COUNT(NEVER_AGAIN(t = (unsigned)this >> 3;))     // STAND-IN: a count
    pos = (int)(res << 1) >> 1;     // STAND-IN: res again (a half has two equal top bits), but GCC sees that only in combine
    do {
      pos--;
      readShortEntry(index[pos], 1, buf);
      r = __builtin_strcasecmp(entry.word, word);
    } while (pos > 0 && r >= 0);
  }
  if (pos == -1) return whole;
  if (pos < count) pos++;
  int last = pos;
  int len = 1;
  bool past = false;
  while (__builtin_strlen(key) >= len && pos < count && !past) {
    copyPrefix(word, key, len);
    word[len] = 0;
    readEntry(index[pos], (u16)len, buf);
    int r = __builtin_strcasecmp(entry.word, word);
    if (r < 0) pos++;
    else if (r == 0) {
      parseEntry(index[pos], buf);
      if (entry.word[len] == 0) whole = pos;
      last = pos;
      len++;
      past = false;
    } else {
      pos++;
      past = true;
    }
  }
  word[len - 1] = 0;
  if (last >= 0) parseEntry(index[last], buf);
  if (__builtin_strcasecmp(entry.word, word) == 0) {
    strncpy(this->key, entry.word, 0x80);
    whole = last;
  } else if (whole >= 0) {
    parseEntry(index[whole], buf);
    strncpy(this->key, entry.word, 0x80);
  } else whole = -1;
  return whole;
}
#undef NEVER_AGAIN
#undef NEVER_AGAIN8
#undef RAISE_COUNT

inline int Dictionary::addFoundKey(int len)
{
  list->addWord(key);
  return __builtin_strlen(key) > len ? __builtin_strlen(key) : len;
}
// splits a text without spaces into words of the dictionary
inline void Dictionary::splitText(char *s, bool everyLetter)
{
  int n = strlen(s);
  list->clear();
  for (int i = 0; i < n; i++) {
    int len = 0;
    *line = 0;
    int j = 0;
    do { line[j] = s[i + j]; j++; } while (i + j < n);
    line[j] = 0;
    if (*line < 0x7f) {
      if ((mode == 0 || mode == 1) && lexitronIndex) {
        if (longestWord(line, index[0], names[0], 0xCF13, "") >= 0) {
          list->addWord(key);
          len = strlen(key);
        }
      }
      if ((mode == 0 || mode == 2) && wordnetIndex) {
        if (longestWord(line, index[3], names[3], 0x2481F, "") >= 0) {
          list->addWord(key);
          if (__builtin_strlen(key) > len) len = __builtin_strlen(key);
        }
      }
      if ((mode == 0 || mode == 3) && cideIndex) {
        if (longestWord(line, index[2], names[2], 0x2A88E, "") >= 0) {
          list->addWord(key);
          if (__builtin_strlen(key) > len) len = __builtin_strlen(key);
        }
      }
    } else if (thaiIndex && longestWord(line, index[1], names[1], 0x7E6C, "") >= 0) len = addFoundKey(len);
    if (!everyLetter) if (len != 0) i = i + len - 1;
  }
}

extern "C" char *copyKey(char *, const char *, unsigned) __asm__("strncpy");
// STAND-IN for code that GCC deleted: a is always b
static inline void goneStandIn(int a, int b)
{
  if (a != b) {
    int q = a;
    q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b;
    q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b;
    q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b; q = q * 3 + b;
    *(volatile int *)0x4000208 = q;
  }
}
// looks a word up, then without its English ending (STAND-IN)
inline int Dictionary::findWord(char *key, int *index, char *buf, int count, char stem_)
{
  bool stem = stem_;
  char word[0x80];
  bool s = false, d = false, es = false, ed = false, ies = false, ied = false, ing = false, inge = false, ion = false, ione = false, er = false, or_ = false, bang = false, dot = false;
  copyKey(word, key, 0x80);
  uint hi, lo;
  unsigned long mid;
  int res;
  bool again;
  do {
    again = false;
    res = -1;
    lo = 0;
    hi = count;
    do {
      mid = ((int)lo + (int)hi) / 2;
      parse(index[mid], 0, buf);
      int r = __builtin_strcasecmp(entry.word, word);
      if (r < 0) lo = mid + 1;
      else if (r > 0) hi = mid - 1;
      else { res = mid; continue; }
      if (((int)lo > (int)hi || ((int)mid == (int)lo && (int)mid == (int)hi)) && mid != -1) res = -2;
    } while (res == -1);
    if (res >= 0) strncpy(this->key, entry.word, 0x80);
    if (res >= 0) return res;
    if (stem) {
      copyKey(word, key, 0x80);
      int len = strlen(word);
      if ((word[len - 1] == 's' || word[len - 1] == 'S') && !s) { word[len - 1] = 0; s = true; again = true; }
      else if (word[len - 1] == '.' && !dot) { word[len - 1] = 0; dot = true; again = true; }
      else if (word[len - 1] == '!' && !bang) { word[len - 1] = 0; bang = true; again = true; }
      else if ((word[len - 1] == 'd' || word[len - 1] == 'D') && !d) { word[len - 1] = 0; d = true; again = true; }
      else if ((word[len - 2] == 'e' || word[len - 2] == 'E') && (word[len - 1] == 's' || word[len - 1] == 'S') && !es) { word[len - 2] = 0; es = true; again = true; }
      else if ((word[len - 2] == 'e' || word[len - 2] == 'E') && (word[len - 1] == 'r' || word[len - 1] == 'R') && !er) { word[len - 2] = 0; er = true; again = true; }
      else if ((word[len - 2] == 'o' || word[len - 2] == 'O') && (word[len - 1] == 'r' || word[len - 1] == 'R') && !or_) { word[len - 2] = 0; or_ = true; again = true; }
      else if ((word[len - 2] == 'e' || word[len - 2] == 'E') && (word[len - 1] == 'd' || word[len - 1] == 'D') && !ed) { word[len - 2] = 0; ed = true; again = true; }
      else if ((word[len - 3] == 'i' || word[len - 3] == 'I') && (word[len - 2] == 'e' || word[len - 2] == 'E') && (word[len - 1] == 's' || word[len - 1] == 'S') && !ies) { word[len - 3] = 'y'; word[len - 2] = 0; ies = true; again = true; }
      else if ((word[len - 3] == 'i' || word[len - 3] == 'I') && (word[len - 2] == 'e' || word[len - 2] == 'E') && (word[len - 1] == 'd' || word[len - 1] == 'D') && !ied) { word[len - 3] = 'y'; word[len - 2] = 0; ied = true; again = true; }
      else if ((word[len - 3] == 'i' || word[len - 3] == 'I') && (word[len - 2] == 'n' || word[len - 2] == 'N') && (word[len - 1] == 'g' || word[len - 1] == 'G') && !ing) { word[len - 3] = 0; ing = true; again = true; }
      else if ((word[len - 3] == 'i' || word[len - 3] == 'I') && (word[len - 2] == 'n' || word[len - 2] == 'N') && (word[len - 1] == 'g' || word[len - 1] == 'G') && !inge) { word[len - 3] = 'e'; word[len - 2] = 0; inge = true; again = true; }
      else if ((word[len - 3] == 'i' || word[len - 3] == 'I') && (word[len - 2] == 'o' || word[len - 2] == 'O') && (word[len - 1] == 'n' || word[len - 1] == 'N') && !ion) { word[len - 3] = 0; ion = true; again = true; }
      else if ((word[len - 3] == 'i' || word[len - 3] == 'I') && (word[len - 2] == 'o' || word[len - 2] == 'O') && (word[len - 1] == 'n' || word[len - 1] == 'N') && !ione) { word[len - 3] = 'e'; word[len - 2] = 0; ione = true; again = true; }
    }
  } while (again);
  goneStandIn((int)key, (int)key);
  return res;
}

static inline void foldThai(char *src, u16 n, char *dst, u16 cap)
{
  u16 i = 0, o = 0;
  while (i < n && o < cap) {
    u8 b = src[i];
    if (b & 0x80) {
      if (b == 0xE0) {
        i++;
        int hi = src[i];
        i++;
        int v = (hi << 8) + src[i];
        if (src[i - 1] == 0xB8) v -= 0xB7E0;
        else if (src[i - 1] == 0xB9) v -= 0xB8A0;
        dst[o] = v;
      }
    } else dst[o] = b;
    o++;
    i++;
  }
  dst[o] = 0;
}
// reads a meaning from the dictionary's text; Thai becomes one byte a letter
inline void Dictionary::readMeaning(DictEntry *where, FILE *file, int fileSize)
{
  *raw = 0;
  if (file) {
    if (where->pos <= fileSize) {
      fseek(file, where->pos, SEEK_SET);
      int n = where->len;
      if (n > cap) n = cap;
      got = n;
      fread(raw, 1, n, file);
      foldThai(raw, got, text, cap);
    } else {
      strncpy(text, "dictionary size is incorrect", cap);
      __asm__ __volatile__("" :: "i"("<font color='#0066ff'>"), "i"("</font>"), "i"("&nbsp;"), "i"("<br><br>"));
    }
  }
}
inline void Dictionary::readMeaning_ool(DictEntry *where, FILE *file, int fileSize) { readMeaning(where, file, fileSize); }
// the length of a word class ("N.", "VT.", "ADJ." ..) at a place in the text, 0 if there is none
inline int Dictionary::wordClassLength(char *s, u16 p)
{
  if ((s[p] == 'N' || s[p] == 'V') && s[p + 1] == '.') return 1;
  if (s[p] == 'V' && s[p + 1] == 'T' && s[p + 2] == '.') return 2;
  if (s[p] == 'S' && s[p + 1] == 'L' && s[p + 2] == '.') return 2;
  if (s[p] == 'V' && s[p + 1] == 'I' && s[p + 2] == '.') return 2;
  if (s[p] == 'A' && s[p + 1] == 'D' && (s[p + 2] == 'J' || s[p + 2] == 'V') && s[p + 3] == '.') return 3;
  if (s[p] == 'A' && s[p + 1] == 'U' && s[p + 2] == 'X' && s[p + 3] == '.') return 3;
  if (s[p] == 'I' && s[p + 1] == 'N' && s[p + 2] == 'T' && s[p + 3] == '.') return 3;
  if (s[p] == 'S' && s[p + 1] == 'U' && s[p + 2] == 'F' && s[p + 3] == '.') return 3;
  if (s[p] == 'I' && s[p + 1] == 'D' && s[p + 2] == 'M' && s[p + 3] == '.') return 3;
  if (s[p] == 'E' && s[p + 1] == 'N' && s[p + 2] == 'D' && s[p + 3] == '.') return 3;
  if (s[p] == 'P' && s[p + 1] == 'R' && s[p + 2] == 'F' && s[p + 3] == '.') return 3;
  if (s[p] == 'A' && s[p + 1] == 'R' && s[p + 2] == 'T' && s[p + 3] == '.') return 3;
  if (s[p] == 'P' && s[p + 1] == 'R' && s[p + 2] == 'O' && s[p + 3] == 'N' && s[p + 4] == '.') return 4;
  if (s[p] == 'C' && s[p + 1] == 'O' && s[p + 2] == 'N' && s[p + 3] == 'J' && s[p + 4] == '.') return 4;
  if (s[p] == 'P' && s[p + 1] == 'R' && s[p + 2] == 'E' && s[p + 3] == 'P' && s[p + 4] == '.') return 4;
  if (s[p] == 'A' && s[p + 1] == 'B' && s[p + 2] == 'B' && s[p + 3] == 'R' && s[p + 4] == '.') return 4;
  if (s[p] == 'C' && s[p + 1] == 'L' && s[p + 2] == 'A' && s[p + 3] == 'S' && s[p + 4] == '.') return 4;
  if (s[p] == 'P' && s[p + 1] == 'H' && s[p + 2] == 'R' && s[p + 3] == 'V' && s[p + 4] == '.') return 4;
  return 0;
}

