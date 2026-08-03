# hypr-type-flow

A minimal Hyprland daemon that restores per-window keyboard layout on focus change. Built for **Arch** and **Omarchy** — works where others break (e.g., walker, layer-shell launchers), with zero flicker and zero broken layouts.

## Why this exists

Most per-window layout tools miss events from layer-shell surfaces like walker, race with manual layout switches, or spawn `hyprctl` on every keystroke. `hypr-type-flow` listens to Hyprland's socket, tracks the real layout index per window, and restores it atomically via `hyprctl switchxkblayout`. No polling, no hacks, no overhead.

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

**System-wide (recommended):**
```bash
sudo ./install.sh
```

**User-local (no sudo):**
```bash
PREFIX=~/.local ./install.sh
```

The installer builds, installs the binary, and adds `exec-once = hypr-type-flow` to your `~/.config/hypr/autostart.conf`. It runs automatically on next Hyprland session.

## Uninstall

```bash
./install.sh --uninstall
```

Removes the binary and the autostart line.

## Manual run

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
└── hyprctl.c       — hyprctl command execution
```

All constants in `include/htf/config.h`.

## License

MIT