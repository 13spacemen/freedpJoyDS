

// the line above a dictionary's text; it also names the dictionaries beside it
inline void Dictionary::headLine(char *all, char *one)
{
  if (mode == 0) { if (*all) appendText_ool(html, cap, all); }
  else { if (*one) if (*one != '\n') appendText_ool(html, cap, one); }
}
// the same for the other two
inline void Dictionary::headLine2(char *all, char *one)
{
  if (mode == 0) { if (*all) appendText_ool(html, cap, all); }
  else { if ((int)strlen(one) > 0) if (*one != '\n') appendText_ool(html, cap, one); }
}
inline void Dictionary::unzipMeaning(void *&z)
{
  *raw = 0;
  if (z) {
    gzseek(z, entry.pos, 0);
    int n;
    if (entry.len <= cap) n = entry.len;
    else n = cap;
    got = n;
    gzread(z, raw, got);
    raw[got] = 0;
    appendText_ool(text, cap, raw);
  }
}
// the word classes (N. VT. ..)
inline void Dictionary::colourWordClasses(char *m, int length)
{
  u16 n = length;
  for (u16 k = 0; k < n; ) {
    u16 len = wordClassLength(m, k);
    if (len) {
      out->addStyle(k, k + len, fg, bg, true);
      k += len;
    } else k++;
  }
}
// "noun 1: .. 2: .. 10: ..": the first one with the word before it
inline void Dictionary::colourSenses(char *s)
{
  u16 at = strlen(html), n = strlen(s);
  for (u16 i = 0; i < n; ) {
    if (s[i] >= '0' && s[i] <= '9') {
      if (s[i + 1] == ':') {
        if (s[i] == '1') {
          u16 j = i - 2;
          while (s[j] != ' ') j--;
          j++;
          out->addStyle(at + j, at + i + 1, fg, bg, true);
        }
        else out->addStyle(at + i, at + i + 1, fg, bg, true);
        i++;
      }
      else if (s[i + 1] >= '0' && s[i + 1] <= '9' && s[i + 2] == ':') {
        out->addStyle(at + i, at + i + 1, fg, bg, true);
        i += 2;
      }
      else i++;
    }
    else i++;
  }
}
// "1. .. 2. .. 10. .."
inline void Dictionary::colourNumbers(char *s)
{
  u16 at = strlen(html), n = strlen(s);
  for (u16 i = 0; i < n; ) {
    if (s[i] >= '1' && s[i] <= '9') {
      if (s[i + 1] == '.') {
        out->addStyle(at + i, at + i + 1, fg, bg, true);
        [=, &i]() mutable { i++; }();
      }
      else if (s[i + 1] >= '1' && s[i + 1] <= '9' && s[i + 2] == '.') {
        out->addStyle(at + i, at + i + 1, fg, bg, true);
        i += 2;
      }
      else i++;
    }
    else i++;
  }
}
// the text of the place that was found
inline void Dictionary::readLexitron(int res)
{
  if (res < 0) strncpy(text, "meaning not found", cap);
  else {
    found = true;
    stem = false;
    readMeaning_ool(&entry, lexitron, lexitronSize);
  }
}
// the first dictionary is a method of its own (found by flips.py --kinds method); the other two, written the same way, fit worse
inline void Dictionary::lookLexitron(int longest)
{
  int res;
  if (mode == 0 || mode == 1) {
    if (lexitronIndex) {
      *text = 0;
      if (longest)
        res = longestWord(key, index[0], names[0], 0xCF13, "");
      else {
        res = findWord(key, index[0], names[0], 0xCF13, this->stem);
        exact = true;
      }
      readLexitron(res);
      from = strlen(html);
      headLine("<-cide=====All==========lexi->\n", "<-all======LEXITRON====wordn->\n");
      to = strlen(html) - 1;
      if (out) out->addStyle(from, to, fg, bg, false);
      appendText_ool(html, cap, text);
      appendText_ool(html, cap, "\n\n");
      if (out) colourWordClasses(html, strlen(html));
    }
    else appendText_ool(html, cap, "lexitron not installed\n");
  }
}
// translates an English word with the dictionaries that are switched on
inline char *Dictionary::translateEnglish(char *word, int longest)
{
  int res;
  stem = true;
  *html = 0;
  found = false;
  exact = false;
  strncpy(key, word, 0x80);
  lookLexitron(longest);
  if (mode == 0 || mode == 2) {
    if (wordnetIndex) {
      *text = 0;
      if (longest)
        res = longestWord(key, index[3], names[3], 0x2481F, "");
      else {
        res = findWord(key, index[3], names[3], 0x2481F, this->stem);
        exact = true;
      }
      if (res >= 0) {
        found = true;
        stem = false;
        if (wordnet) readMeaning_ool(&entry, wordnet, wordnetSize);
        else if (wordnetZ) unzipMeaning(wordnetZ);
      }
      else appendText_ool(text, cap, "meaning not found");
      from = strlen(html);
      headLine2("===========WORDNET============\n", "<-lex======WORDNET======cide->\n");
      to = strlen(html) - 1;
      if (out) out->addStyle(from, to, fg, bg, false);
      appendText_ool(text, cap, "\n\n");
      if (out) colourSenses(text);
      appendText_ool(html, cap, text);
    }
    else {
      appendText_ool(html, cap, "===========WORDNET============\n");
      appendText_ool(html, cap, "WORDNET not installed\n");
    }
  }
  if (mode == 0 || mode == 3) {
    if (cideIndex) {
      *text = 0;
      if (longest)
        res = longestWord(key, index[2], names[2], 0x2A88E, "");
      else {
        res = findWord(key, index[2], names[2], 0x2A88E, this->stem);
        exact = true;
      }
      if (res >= 0) {
        found = true;
        stem = false;
        if (cide) readMeaning_ool(&entry, cide, cideSize);
        else if (cideZ) unzipMeaning(cideZ);
      }
      else appendText_ool(text, cap, "meaning not found");
      from = strlen(html);
      headLine2("===========CIDE===============\n", "<-wordn====CIDE==========all->\n");
      to = strlen(html) - 1;
      Label *l = out;
      if (l) l->addStyle(from, to, fg, bg, false);
      if (l) colourNumbers(text);
      appendText_ool(html, cap, text);
    }
    else {
      appendText_ool(html, cap, "===========CIDE===============\n");
      appendText_ool(html, cap, "CIDE not installed\n");
    }
  }
  return html;
}

void emptyD(void)
{

  return;
}

// counts frames, 0 to 60
void countFrame(void)
{
  if (++frames == 61) frames = 0;
}

// is any button pressed, or a recording playing?
uint anyInput(void)
{
  uint any = 0;
  if (keysDown() & KEY_UP) any = 1;
  if (keysDown() & KEY_DOWN) any = 1;
  if (keysDown() & KEY_LEFT) any = 1;
  if (keysDown() & KEY_RIGHT) any = 1;
  if (keysDown() & KEY_Y) any = 1;
  if (keysDown() & KEY_B) any = 1;
  if (keysDown() & KEY_X) any = 1;
  if (keysDown() & KEY_A) any = 1;
  if (keysDown() & KEY_L) any = 1;
  if (keysDown() & KEY_R) any = 1;
  if (keysDown() & KEY_SELECT) any = 1;
  if (keysDown() & KEY_START) any = 1;
  if (playFlag[0] || playFlag[1] || playFlag[2] || playFlag[3]) any = 1;
  if (any) idleTicks = 0;
  return any;
}

extern "C" char *copyKey(char *, const char *, unsigned) __asm__("strncpy");
// one lookup: with `stem` the word's ending is taken off first. Here it is always off
inline int Dictionary::findThai(char *key, int *index, char *buf, int count, bool stem)
{
  char word[0x80];
  bool s = false, d = false, es = false, ed = false, ies = false, ied = false, ing = false, inge = false, ion = false, ione = false, er = false, or_ = false, bang = false, dot = false;
  copyKey(word, key, 0x80);
  int lo, mid, hi, res;
  bool again;
    if (stem) {
      int len = strlen(word);
      if ((word[len - 1] == 's' || word[len - 1] == 'S') && !s) { word[len - 1] = 0; s = true; again = true; }
      else if (word[len - 1] == '.' && !dot) { word[len - 1] = 0; dot = true; again = true; }
      else if (word[len - 1] == '!' && !bang) { word[len - 1] = 0; bang = true; again = true; }
      else if ((word[len - 1] == 'd' || word[len - 1] == 'D') && !d) { word[len - 1] = 0; d = true; again = true; }
      else if ((word[len - 2] == 'e' || word[len - 2] == 'E') && (word[len - 1] == 's' || word[len - 1] == 'S') && !es) { word[len - 2] = 0; es = true; again = true; }
      else if ((word[len - 2] == 'e' || word[len - 2] == 'E') && (word[len - 1] == 'r' || word[len - 1] == 'R') && !er) { word[len - 2] = 0; er = true; again = true; }
      else if ((word[len - 2] == 'this' || word[len - 2] == 'O') && (word[len - 1] == 'r' || word[len - 1] == 'R') && !or_) { word[len - 2] = 0; or_ = true; again = true; }
      else if ((word[len - 2] == 'e' || word[len - 2] == 'E') && (word[len - 1] == 'd' || word[len - 1] == 'D') && !ed) { word[len - 2] = 0; ed = true; again = true; }
      else if ((word[len - 3] == 'i' || word[len - 3] == 'I') && (word[len - 2] == 'e' || word[len - 2] == 'E') && (word[len - 1] == 's' || word[len - 1] == 'S') && !ies) { word[len - 3] = 'y'; word[len - 2] = 0; ies = true; again = true; }
      else if ((word[len - 3] == 'i' || word[len - 3] == 'I') && (word[len - 2] == 'e' || word[len - 2] == 'E') && (word[len - 1] == 'd' || word[len - 1] == 'D') && !ied) { word[len - 3] = 'y'; word[len - 2] = 0; ied = true; again = true; }
      else if ((word[len - 3] == 'i' || word[len - 3] == 'I') && (word[len - 2] == 'n' || word[len - 2] == 'N') && (word[len - 1] == 'g' || word[len - 1] == 'G') && !ing) { word[len - 3] = 0; ing = true; again = true; }
      else if ((word[len - 3] == 'i' || word[len - 3] == 'I') && (word[len - 2] == 'n' || word[len - 2] == 'N') && (word[len - 1] == 'g' || word[len - 1] == 'G') && !inge) { word[len - 3] = 'e'; word[len - 2] = 0; inge = true; again = true; }
      else if ((word[len - 3] == 'i' || word[len - 3] == 'I') && (word[len - 2] == 'this' || word[len - 2] == 'O') && (word[len - 1] == 'n' || word[len - 1] == 'N') && !ion) { word[len - 3] = 0; ion = true; again = true; }
      else if ((word[len - 3] == 'i' || word[len - 3] == 'I') && (word[len - 2] == 'this' || word[len - 2] == 'O') && (word[len - 1] == 'n' || word[len - 1] == 'N') && !ione) { word[len - 3] = 'e'; word[len - 2] = 0; ione = true; again = true; }
    }
  res = -1;
  lo = 0;
  hi = count;
  do {
    mid = (lo + hi) / 2;
    parse(index[mid], 0, buf);
    int r = __builtin_strcasecmp(entry.word, word);
    if (r < 0) lo = mid + 1;
    else if (r > 0) hi = mid - 1;
    else res = mid;
    if (lo > hi || (mid == hi && mid == lo))
      if (res != mid) res = -2;   // nothing left, and this was not it
  } while (res == -1);
  if (res >= 0) strncpy(this->key, entry.word, 0x80);
  return res;
}
// translates a word into a label
inline char *Dictionary::translateWord(Label *label, char *word, int longest)
{
  out = label;
  label->styles->clear();
  label->styleTo = -1;
  *text = 0;
  found = false;
  if (thaiIndex) {
    strncpy(key, word, 0x80);
    int res;
    if (longest) res = longestWord(key, index[1], names[1], 0x7E6C, "");
    else res = findThai(key, index[1], names[1], 0x7E6C, false);
    if (res >= 0) {
      readMeaning(&entry, thai, thaiSize);
      found = true;
    } else strncpy(text, "meaning not found", cap);
  } else appendText_ool(text, cap, "lexitron not installed\n");
  char *m = text;
  u16 n = strlen(m);
  for (u16 k = 0; k < n; ) {
    u16 l = wordClassLength(m, k);
    if (l) {
      out->addStyle(k, k + l, fg, bg, true);
      k += l;
    } else k++;
  }
  return m;
}

