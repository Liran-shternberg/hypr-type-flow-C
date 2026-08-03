#ifndef HTF_CONFIG_H
#define HTF_CONFIG_H

#define _POSIX_C_SOURCE 200112L

#define HYPR_ENV_RETRY_MAX      30
#define HYPR_ENV_RETRY_DELAY_S   1
#define HYPR_SOCKET_PATH_MAX   256
#define HYPR_SOCKET_READ_BUF  4096
#define HYPR_EVENT_LINE_MAX    4096

#define HYPR_DEFAULT_LAYOUT  "English (US)"
#define HYPR_MAX_WINDOWS      64
#define HYPR_WINDOW_ADDR_LEN  32
#define HYPR_LAYOUT_NAME_LEN  64

#define HYPR_DEFAULT_LAYOUT_INDEX 0

#define HYPRCTL_CMD_MAX      512

#ifndef HTF_DEBUG
#define HTF_DEBUG 0
#endif

#if HTF_DEBUG
#define DEBUG_LOG(fmt, ...) fprintf(stderr, "[DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
#define DEBUG_LOG(fmt, ...) ((void)0)
#endif

#endif
