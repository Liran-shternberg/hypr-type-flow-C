#include "htf/config.h"
#include "htf/event_loop.h"
#include "htf/event_parser.h"
#include "htf/socket.h"
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

static volatile sig_atomic_t g_running = 1;

static void handle_signal(int sig) {
  (void)sig;
  g_running = 0;
}

int main(void) {
  signal(SIGINT, handle_signal);
  signal(SIGTERM, handle_signal);

  setvbuf(stdout, NULL, _IOLBF, 0);

  const char *runtime_dir = NULL;
  const char *hypr_sig = NULL;

  wait_for_hypr_env(&runtime_dir, &hypr_sig);

  int sock_fd = connect_to_hypr_socket(runtime_dir, hypr_sig);

  int ret = event_loop(sock_fd, parse_event);

  close(sock_fd);
  return ret == 0 ? 0 : 1;
}
