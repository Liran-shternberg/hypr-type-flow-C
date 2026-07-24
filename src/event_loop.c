#include "htf/event_loop.h"
#include "htf/config.h"
#include <stdio.h>
#include <unistd.h>

int event_loop(int sock_fd, event_callback cb) {
  char buf[HYPR_SOCKET_READ_BUF];
  char line_buf[HYPR_EVENT_LINE_MAX] = {0};
  size_t line_len = 0;

  while (1) {
    ssize_t n = read(sock_fd, buf, sizeof(buf));
    if (n == 0) {
      fprintf(stderr, "socket closed by Hyprland\n");
      return 0;
    }
    if (n < 0) {
      perror("read");
      return -1;
    }

    for (ssize_t i = 0; i < n; i++) {
      if (buf[i] == '\n') {
        line_buf[line_len] = '\0';
        cb(line_buf);
        line_len = 0;
      } else {
        if (line_len < sizeof(line_buf) - 1) {
          line_buf[line_len++] = buf[i];
        }
      }
    }
  }
}
