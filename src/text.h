// Helpers for C strings.
#pragma once
#include <nds.h>
#include <sys/types.h>

// An empty string with room for `size` characters.
inline char *newText(uint size) { return new char[size + 1](); }

// Copies `src` to a string that has room for `size` characters, and cuts off what doesn't fit.
void copyString(char *dst, uint size, const char *src);

// Appends `src` to a string that has room for `size` characters, and cuts off what doesn't fit.
void appendText(char *dst, uint size, const char *src);

// The program uses TIS-620: ASCII, and one byte for a Thai letter.
inline bool isLatin(u8 c) { return c >= 0x20 && c <= 0x7e; }
inline bool isThai(u8 c) { return c >= 0xa1 && c <= 0xfb; }
inline bool startsThai(const char *s) { return (u8)*s >= 0x7f; }
