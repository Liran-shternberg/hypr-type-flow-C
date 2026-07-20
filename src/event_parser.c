#include "event_parser.h"
#include "config.h"
#include <stdio.h>
#include <string.h>

/* ---------- window map: window address -> last used layout ---------- */

typedef struct {
  char addr[HYPR_WINDOW_ADDR_LEN];
  char layout[HYPR_LAYOUT_NAME_LEN];
  int used;
} WindowEntry;

static WindowEntry map[HYPR_MAX_WINDOWS];

static void window_map_set(const char *addr, const char *layout) {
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

static const char *window_map_get(const char *addr) {
  for (int i = 0; i < HYPR_MAX_WINDOWS; i++) {
    if (map[i].used && strcmp(map[i].addr, addr) == 0) {
      return map[i].layout;
    }
  }
  return NULL;
}

/* ---------- persistent state across events ---------- */

static char current_layout[HYPR_LAYOUT_NAME_LEN] = "";
static char current_window[HYPR_WINDOW_ADDR_LEN] = "";

/* ---------- event handlers ---------- */

static void handle_layout_change(const char *data) {
  char kb_name[HYPR_LAYOUT_NAME_LEN];
  char layout_name[HYPR_LAYOUT_NAME_LEN];

  const char *comma = strchr(data, ',');
  if (comma == NULL)
    return;

  size_t name_len = comma - data;
  if (name_len >= sizeof(kb_name))
    name_len = sizeof(kb_name) - 1;
  strncpy(kb_name, data, name_len);
  kb_name[name_len] = '\0';

  strncpy(layout_name, comma + 1, sizeof(layout_name) - 1);
  layout_name[sizeof(layout_name) - 1] = '\0';

  if (strstr(kb_name, "virtual-keyboard") != NULL) {
    return;
  }

  if (strcmp(layout_name, current_layout) != 0) {
    printf("LAYOUT CHANGED: %s -> %s\n", current_layout, layout_name);
    strncpy(current_layout, layout_name, sizeof(current_layout) - 1);
    current_layout[sizeof(current_layout) - 1] = '\0';
  }
}

static void handle_window_focus_change(const char *new_addr) {
  if (current_window[0] != '\0') {
    window_map_set(current_window, current_layout);
  }

  const char *saved_layout = window_map_get(new_addr);
  if (saved_layout != NULL) {
    printf("[restore] addr=%s saved_layout=%s\n", new_addr, saved_layout);
  } else {
    printf("[new] addr=%s -> default_layout=%s\n", new_addr, HYPR_DEFAULT_LAYOUT);
    strncpy(current_layout, HYPR_DEFAULT_LAYOUT, sizeof(current_layout) - 1);
    current_layout[sizeof(current_layout) - 1] = '\0';
  }

  strncpy(current_window, new_addr, sizeof(current_window) - 1);
  current_window[sizeof(current_window) - 1] = '\0';
}

static void handle_layer_open(const char *layer_name) {
  if (strcmp(layer_name, "walker") != 0)
    return;

  if (current_window[0] != '\0') {
    window_map_set(current_window, current_layout);
  }

  printf("[layer-open] forcing default layout %s\n", HYPR_DEFAULT_LAYOUT);
  strncpy(current_layout, HYPR_DEFAULT_LAYOUT, sizeof(current_layout) - 1);
  current_layout[sizeof(current_layout) - 1] = '\0';
}

static void handle_layer_close(const char *layer_name) {
  if (strcmp(layer_name, "walker") != 0)
    return;

  const char *saved_layout = window_map_get(current_window);
  const char *restore_to =
      (saved_layout != NULL) ? saved_layout : HYPR_DEFAULT_LAYOUT;

  printf("[layer-close] restoring layout %s\n", restore_to);
  strncpy(current_layout, restore_to, sizeof(current_layout) - 1);
  current_layout[sizeof(current_layout) - 1] = '\0';
}

/* ---------- dispatch ---------- */

void parse_event(const char *line) {
  const char *sep = strstr(line, ">>");
  if (sep == NULL)
    return;

  char type[32];
  char data[256];

  size_t type_len = sep - line;
  if (type_len >= sizeof(type))
    type_len = sizeof(type) - 1;
  strncpy(type, line, type_len);
  type[type_len] = '\0';

  strncpy(data, sep + 2, sizeof(data) - 1);
  data[sizeof(data) - 1] = '\0';

  if (strcmp(type, "activelayout") == 0) {
    handle_layout_change(data);
  } else if (strcmp(type, "activewindowv2") == 0) {
    handle_window_focus_change(data);
  } else if (strcmp(type, "openlayer") == 0) {
    handle_layer_open(data);
  } else if (strcmp(type, "closelayer") == 0) {
    handle_layer_close(data);
  }
}
