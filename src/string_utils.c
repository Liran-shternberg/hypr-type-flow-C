#include "htf/string_utils.h"
#include <string.h>

int str_before_delim(const char *input, char delim, char *out, size_t out_size) {
  if (out_size == 0)
    return -1;

  const char *pos = strchr(input, delim);
  if (pos == NULL)
    return -1;

  size_t len = (size_t)(pos - input);
  if (len >= out_size)
    len = out_size - 1;

  memcpy(out, input, len);
  out[len] = '\0';
  return (int)len;
}
