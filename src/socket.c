#include "htf/socket.h"
#include "htf/config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

void wait_for_hypr_env(const char **runtime_dir_out,
                       const char **hypr_sig_out) {
  int attempts = 0;
  const char *rd, *sig;
  while ((rd = getenv("XDG_RUNTIME_DIR")) == NULL ||
         (sig = getenv("HYPRLAND_INSTANCE_SIGNATURE")) == NULL) {
    if (++attempts > HYPR_ENV_RETRY_MAX) {
      fprintf(stderr, "timed out waiting for Hyprland env vars\n");
      exit(EXIT_FAILURE);
    }
    sleep(HYPR_ENV_RETRY_DELAY_S);
  }
  *runtime_dir_out = rd;
  *hypr_sig_out = sig;
}

int connect_to_hypr_socket(const char *runtime_dir, const char *hypr_sig) {
  char socket_path[HYPR_SOCKET_PATH_MAX];
  snprintf(socket_path, sizeof(socket_path), "%s/hypr/%s/.socket2.sock",
           runtime_dir, hypr_sig);

  int sock_fd = socket(AF_UNIX, SOCK_STREAM, 0);
  if (sock_fd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_un addr;
  memset(&addr, 0, sizeof(addr));
  addr.sun_family = AF_UNIX;
  strncpy(addr.sun_path, socket_path, sizeof(addr.sun_path) - 1);

  if (connect(sock_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("connect");
    close(sock_fd);
    exit(EXIT_FAILURE);
  }

  return sock_fd;
}
