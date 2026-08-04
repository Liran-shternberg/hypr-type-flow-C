#include "htf/window_map.h"
#include "htf/config.h"
#include <stdio.h>
#include <string.h>

typedef struct {
  char addr[HYPR_WINDOW_ADDR_LEN];
  int layout_index;
  int used;
} WindowEntry;

static WindowEntry map[HYPR_MAX_WINDOWS];

void window_map_set(const char *addr, int layout_index) {
  for (int i = 0; i < HYPR_MAX_WINDOWS; i++) {
    if (map[i].used && strcmp(map[i].addr, addr) == 0) {
      map[i].layout_index = layout_index;
      return;
    }
  }
  for (int i = 0; i < HYPR_MAX_WINDOWS; i++) {
    if (!map[i].used) {
      strncpy(map[i].addr, addr, sizeof(map[i].addr) - 1);
      map[i].addr[sizeof(map[i].addr) - 1] = '\0';
      map[i].layout_index = layout_index;
      map[i].used = 1;
      printf("[map] added addr=%s layout=%d\n", addr, layout_index);
      return;
    }
  }
  fprintf(stderr, "window map full, dropping entry for %s\n", addr);
}

int window_map_get(const char *addr, int *out_index) {
  for (int i = 0; i < HYPR_MAX_WINDOWS; i++) {
    if (map[i].used && strcmp(map[i].addr, addr) == 0) {
      *out_index = map[i].layout_index;
      return 1;
    }
  }
  return 0;
}

void window_map_delete(const char *addr) {
  for (int i = 0; i < HYPR_MAX_WINDOWS; i++) {
    if (map[i].used && strcmp(map[i].addr, addr) == 0) {
      map[i].used = 0;
      printf("[map] removed addr=%s\n", addr);
      return;
    }
  }
  printf("[map] delete miss addr=%s\n", addr);
}
