#include "text.h"
#include <string.h>

void copyString(char *dst, uint size, const char *src)
{
  strncpy(dst, src, size);
  dst[size] = 0;
}

void appendText(char *dst, uint size, const char *src)
{
  uint length = strlen(dst);
  if (length < size) strncat(dst, src, size - length);
}
