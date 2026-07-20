#include "config.h"
#include "hyprctl.h"
#include <stdio.h>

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
