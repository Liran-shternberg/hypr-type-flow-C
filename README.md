# hypr-type-flow

A minimal Hyprland daemon that restores per-window keyboard layout on focus change. Made for **Hyprland** and tailor-made for **Omarchy** — but works in both cases.

```
   ┌────────────┐    ┌────────────┐    ┌────────────┐
   │   Editor   │    │  Terminal  │    │  Browser   │
   │   EN/US    │    │   EN/US    │    │    DE      │
   └─────┬──────┘    └─────┬──────┘    └─────┬──────┘
         │                 │                 │
         └─────────────────┼─────────────────┘
                           │  focus change
                           ▼
                  ┌──────────────────┐
                  │  hypr-type-flow  │
                  └──────────────────┘
                           │  switchxkblayout
                           ▼
               each window keeps its own layout
```

## Why this exists

`hypr-type-flow` is a better implementation of existing per-window layout plugins. Most tools miss events from layer-shell surfaces like walker, race with manual layout switches, or spawn `hyprctl` on every keystroke. `hypr-type-flow` listens to Hyprland's socket, tracks the real layout index per window, and restores it atomically via `hyprctl switchxkblayout`. No polling, no hacks, no overhead.

## Features

- **Per-window layout memory** — each window remembers its last layout
- **Layer-shell aware** — forces default on open, restores on close (walker is one example where others fail)
- **Lightweight** — ~400 lines C, single binary, ~500KB RSS, no background threads or polling

## Requirements

- Linux with **Hyprland** ≥ 0.40
- **GCC** or **Clang** (C11)
- `hyprctl` in `$PATH`

## Build

```bash
make
```

Override compiler/flags if needed:

```bash
make CC=clang CFLAGS="-O2 -DNDEBUG"
```

## Install

```bash
./install.sh
```

The installer builds, installs the binary to `~/.local/bin`, and adds `exec-once = ~/.local/bin/hypr-type-flow` (absolute path, so it works regardless of the session's `PATH`) to your `~/.config/hypr/autostart.conf`. It runs automatically on next Hyprland session.

## Uninstall

```bash
./install.sh --uninstall
```

Removes the binary and the autostart line.

## Manual run

First build the binary with `make` (see [Build](#build)):

```bash
make
```

Then run the daemon:

```bash
hypr-type-flow
```

The daemon waits for Hyprland's environment (`XDG_RUNTIME_DIR`, `HYPRLAND_INSTANCE_SIGNATURE`), connects to `.socket2.sock`, and begins tracking.

## Architecture

```
main.c
├── socket.c        — env wait + unix socket connect
├── event_loop.c    — line-oriented socket read loop
├── event_parser.c  — event dispatch + per-window layout map
├── window_map.c    — addr → layout_index storage
├── string_utils.c  — string helpers (e.g. split before delimiter)
└── hyprctl.c       — hyprctl command execution
```

All constants in `include/htf/config.h`.

## License

MIT