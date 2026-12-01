#include "htf/event_parser.h"
#include "htf/config.h"
#include "htf/hyprctl.h"
#include "htf/string_utils.h"
#include "htf/window_map.h"
#include <stdio.h>
#include <string.h>

/* ---------- persistent state across events ---------- */

static int current_layout = HYPR_DEFAULT_LAYOUT_INDEX;
static char current_window[HYPR_WINDOW_ADDR_LEN] = "";
static int in_overlay = 0;

/* ---------- event handlers ---------- */

static void switch_to_layout(int target, int force) {
  if (!force && target == current_layout)
    return;

  char args[128];
  snprintf(args, sizeof(args), "switchxkblayout all %d", target);
  run_hyprctl_command(args);

  current_layout = target;
}

static void handle_layout_change(const char *data) {
  char kb_name[HYPR_LAYOUT_NAME_LEN];

  if (str_before_delim(data, ',', kb_name, sizeof(kb_name)) < 0)
    return;

  if (strstr(kb_name, "virtual-keyboard") != NULL) {
    DEBUG_LOG("ignoring layout event from virtual device: %s", kb_name);
    return;
  }

  int real_index = get_active_layout_index(kb_name);
  if (real_index < 0) {
    fprintf(stderr, "could not read active layout index for %s\n", kb_name);
    return;
  }

  if (real_index != current_layout) {
    printf("LAYOUT CHANGED: %d -> %d\n", current_layout, real_index);
    current_layout = real_index;
  }

  /* keep the per-window table live, except while an overlay owns the layout */
  if (!in_overlay && current_window[0] != '\0')
    window_map_set(current_window, current_layout);
}

static void handle_window_focus_change(const char *new_addr) {
  in_overlay = 0;

  if (new_addr[0] == '\0') {
    if (current_window[0] != '\0') {
      window_map_set(current_window, current_layout);
    }
    current_window[0] = '\0';
    return;
  }

  if (current_window[0] != '\0') {
    window_map_set(current_window, current_layout);
  }

  int saved_layout;
  if (window_map_get(new_addr, &saved_layout)) {
    printf("[restore] addr=%s saved_layout=%d\n", new_addr, saved_layout);
    switch_to_layout(saved_layout, 0);
  } else {
    printf("[new] addr=%s -> default_layout=%d\n", new_addr,
           HYPR_DEFAULT_LAYOUT_INDEX);
    switch_to_layout(HYPR_DEFAULT_LAYOUT_INDEX, 0);
  }

  strncpy(current_window, new_addr, sizeof(current_window) - 1);
  current_window[sizeof(current_window) - 1] = '\0';
}

/* Any layer mapping or any submap being set means a menu/panel just took the
   keyboard, whatever it is called. Both a panel and the launcher can map
   several surfaces, so only the transition counts. */
static void overlay_enter(void) {
  if (in_overlay)
    return;

  in_overlay = 1;
  current_window[0] = '\0';
  printf("[overlay] enter -> default layout %d\n", HYPR_DEFAULT_LAYOUT_INDEX);
  switch_to_layout(HYPR_DEFAULT_LAYOUT_INDEX, 1);
}

/* The menu closing refocuses a window, and that regular focus event restores
   the layout from the table. This only clears the flag. */
static void overlay_leave(void) {
  if (!in_overlay)
    return;

  in_overlay = 0;
  printf("[overlay] leave\n");
}

static void handle_window_close(const char *addr) {
  window_map_delete(addr);
  if (current_window[0] != '\0' && strcmp(current_window, addr) == 0)
    current_window[0] = '\0';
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
    char addr[HYPR_WINDOW_ADDR_LEN];
    if (str_before_delim(data, ',', addr, sizeof(addr)) >= 0) {
      handle_window_focus_change(addr);
    } else {
      handle_window_focus_change(data);
    }
  } else if (strcmp(type, "openlayer") == 0) {
    overlay_enter();
  } else if (strcmp(type, "closelayer") == 0) {
    overlay_leave();
  } else if (strcmp(type, "submap") == 0) {
    if (data[0] == '\0')
      overlay_leave();
    else
      overlay_enter();
  } else if (strcmp(type, "closewindow") == 0) {
    handle_window_close(data);
  }
}
