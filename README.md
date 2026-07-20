# hypr-type-flow

A C daemon that connects to the Hyprland Unix socket and tracks per-window
keyboard layout state.  When the active window or keyboard layout changes,
the daemon logs the transition and remembers which layout each window was
using.

## Requirements

- Linux with Hyprland running
- GCC / Clang
- POSIX environment (standard libc, POSIX sockets)

## Build

```sh
make
```

Optionally override the compiler or flags:

```sh
make CC=clang CFLAGS="-O2 -DNDEBUG"
```

## Install

```sh
make install
```

Respects `PREFIX` (default `/usr/local`) and `DESTDIR` for packagers.

## Run

```sh
./hypr-type-flow
```

The daemon waits for the Hyprland environment variables
(`XDG_RUNTIME_DIR` + `HYPRLAND_INSTANCE_SIGNATURE`) to appear, connects to
the Hyprland socket, and begins reading events.

## Signals

| Signal   | Behaviour                  |
|----------|----------------------------|
| `SIGINT` | Graceful shutdown          |
| `SIGTERM`| Graceful shutdown          |

## Architecture

```
main.c
 ├── socket.h / socket.c          env wait + unix socket connect
 ├── event_loop.h / event_loop.c  callback-based socket read loop
 └── event_parser.h / event_parser.c  parse >>dispatch events
                                         └── hyprctl.h / hyprctl.c
```

- **socket** — Waits for Hyprland's environment variables, then connects to
   its Unix domain socket (`.socket2.sock`).
- **event_loop** — Reads raw bytes from the socket, splits on `\n`, and
   invokes a callback for each complete line.
- **event_parser** — Parses event lines (`type>>data`), updates an
   internal per-window layout map, and prints state transitions.
- **hyprctl** — Utility module calling `hyprctl` via `popen(3)`.

## Configuration

Tunable constants live in `src/config.h` (buffer sizes, retry limits,
max tracked windows, default layout name, etc.).

## License

MIT
