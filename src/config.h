#ifndef CONFIG_H
#define CONFIG_H

#define _POSIX_C_SOURCE 200112L

/* ---- environment / socket ---- */
#define HYPR_ENV_RETRY_MAX      30
#define HYPR_ENV_RETRY_DELAY_S   1
#define HYPR_SOCKET_PATH_MAX   256
#define HYPR_SOCKET_READ_BUF  4096
#define HYPR_EVENT_LINE_MAX    4096

/* ---- window / layout tracking ---- */
#define HYPR_DEFAULT_LAYOUT  "English (US)"
#define HYPR_MAX_WINDOWS      64
#define HYPR_WINDOW_ADDR_LEN  32
#define HYPR_LAYOUT_NAME_LEN  64

/* ---- hyprctl ---- */
#define HYPRCTL_CMD_MAX      512

#endif
