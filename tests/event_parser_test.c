#include "htf/event_parser.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static int stub_layout_index = 0;
static int last_switch_target = -1;

int get_active_layout_index(const char *device_name) {
  (void)device_name;
  return stub_layout_index;
}

void run_hyprctl_command(const char *args) {
  sscanf(args, "switchxkblayout all %d", &last_switch_target);
}

int main(void) {
  parse_event("activewindowv2>>0xAAA");
  parse_event("activewindowv2>>0xBBB");
  parse_event("activewindowv2>>0xAAA");

  stub_layout_index = 1;
  parse_event("activelayout>>at-translated-set-2-keyboard,English (US)");

  parse_event("activewindowv2>>");

  last_switch_target = -1;
  parse_event("activewindowv2>>0xAAA");
  assert(last_switch_target != 0 && "bug: stale layout restored after unfocus to nothing");

  parse_event("activewindowv2>>0xBBB");
  last_switch_target = -1;
  parse_event("activewindowv2>>0xAAA");
  assert(last_switch_target == 1 && "layout 1 was not persisted for the window");

  printf("all assertions passed\n");
  return 0;
}
