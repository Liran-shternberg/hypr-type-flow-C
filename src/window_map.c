#include "htf/window_map.h"
#include "htf/config.h"
#include <stdio.h>
#include <string.h>

typedef struct {
  char addr[HYPR_WINDOW_ADDR_LEN];
  char layout[HYPR_LAYOUT_NAME_LEN];
  int used;
} WindowEntry;

static WindowEntry map[HYPR_MAX_WINDOWS];

void window_map_set(const char *addr, const char *layout) {
  for (int i = 0; i < HYPR_MAX_WINDOWS; i++) {
    if (map[i].used && strcmp(map[i].addr, addr) == 0) {
      strncpy(map[i].layout, layout, sizeof(map[i].layout) - 1);
      map[i].layout[sizeof(map[i].layout) - 1] = '\0';
      return;
    }
  }
  for (int i = 0; i < HYPR_MAX_WINDOWS; i++) {
    if (!map[i].used) {
      strncpy(map[i].addr, addr, sizeof(map[i].addr) - 1);
      map[i].addr[sizeof(map[i].addr) - 1] = '\0';
      strncpy(map[i].layout, layout, sizeof(map[i].layout) - 1);
      map[i].layout[sizeof(map[i].layout) - 1] = '\0';
      map[i].used = 1;
      return;
    }
  }
  fprintf(stderr, "window map full, dropping entry for %s\n", addr);
}

const char *window_map_get(const char *addr) {
  for (int i = 0; i < HYPR_MAX_WINDOWS; i++) {
    if (map[i].used && strcmp(map[i].addr, addr) == 0) {
      return map[i].layout;
    }
  }
  return NULL;
}
