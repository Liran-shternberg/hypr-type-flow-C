#include "htf/hyprctl.h"
#include "htf/config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// this is per device i need to ask if its needed like that or should we do it
// in bulk for all keyboards availble ? i think we should do it for all
// keyboards in bulk instead of passing each keyboard but we can just use this
// function in a loop later but maybe its bloated and not good.
int get_active_layout_index(const char *device_name) {
  FILE *fp = popen("hyprctl -j devices", "r");
  if (fp == NULL) {
    perror("popen");
    return -1;
  }

  char buffer[8192];
  size_t total_read = 0;
  size_t n;
  while ((n = fread(buffer + total_read, 1, sizeof(buffer) - total_read - 1,
                    fp)) > 0) {
    total_read += n;
    if (total_read >= sizeof(buffer) - 1)
      break;
  }
  buffer[total_read] = '\0';
  pclose(fp);

  char search_name[128];
  snprintf(search_name, sizeof(search_name), "\"%s\"", device_name);

  const char *device_pos = strstr(buffer, search_name);
  if (device_pos == NULL) {
    fprintf(stderr, "device %s not found in hyprctl output\n", device_name);
    return -1;
  }

  const char *index_key = strstr(device_pos, "\"active_layout_index\"");
  if (index_key == NULL) {
    fprintf(stderr, "active_layout_index not found for %s\n", device_name);
    return -1;
  }

  const char *colon = strchr(index_key, ':');
  if (colon == NULL)
    return -1;

  int index = atoi(colon + 1);
  return index;
}

void run_hyprctl_command(const char *args) {
  char command[HYPRCTL_CMD_MAX];
  snprintf(command, sizeof(command), "hyprctl %s", args);

  FILE *fp = popen(command, "r");
  if (fp == NULL) {
    perror("popen");
    return;
  }

  char discard[256];
  while (fread(discard, 1, sizeof(discard), fp) > 0) {
    /* intentionally empty */
  }

  int status = pclose(fp);
  if (status != 0) {
    fprintf(stderr, "hyprctl command failed: %s\n", command);
  }
}
