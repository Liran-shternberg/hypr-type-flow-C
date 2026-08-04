#ifndef HTF_STRING_UTILS_H
#define HTF_STRING_UTILS_H

#include <stddef.h>

/* Extract the substring of `input` before the first `delim` character.
   Writes the result into `out` (NUL-terminated, at most out_size-1 chars).
   Returns the length of the extracted substring, or -1 if `delim` is not found. */
int str_before_delim(const char *input, char delim, char *out, size_t out_size);

#endif