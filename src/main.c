#include "config.h"
#include "socket.h"
#include "event_loop.h"
#include "event_parser.h"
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

  const char *runtime_dir = NULL;
  const char *hypr_sig = NULL;

  wait_for_hypr_env(&runtime_dir, &hypr_sig);

  int sock_fd = connect_to_hypr_socket(runtime_dir, hypr_sig);

  int ret = event_loop(sock_fd, parse_event);

  close(sock_fd);
  return ret == 0 ? 0 : 1;
}
