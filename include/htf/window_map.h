#ifndef HTF_WINDOW_MAP_H
#define HTF_WINDOW_MAP_H

void window_map_set(const char *addr, int layout_index);
int  window_map_get(const char *addr, int *out_index);
void window_map_delete(const char *addr);

#endif