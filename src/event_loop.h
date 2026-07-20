#ifndef EVENT_LOOP_H
#define EVENT_LOOP_H

typedef void (*event_callback)(const char *line);

int event_loop(int sock_fd, event_callback cb);

#endif
