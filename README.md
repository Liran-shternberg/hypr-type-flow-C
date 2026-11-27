# hypr-type-flow

**Every window keeps its own keyboard layout.** A tiny background service for
[Omarchy](https://omarchy.org) Quattro that remembers the layout you were typing
in per window, and puts it back when you focus that window again.

![hypr-type-flow](preview.png)

## Why this exists

Most per-window layout tools miss layer-shell surfaces like walker, race with a
manual layout switch, or spawn `hyprctl` on every keystroke. hypr-type-flow
listens to Hyprland's event socket, tracks the real layout index per window, and
restores it once per focus change — no polling, no key hooks, no overhead.

## Install (Omarchy Quattro)

```bash
omarchy plugin add https://github.com/Liran-shternberg/hypr-type-flow-C.git --enable
```

That is the whole install. On first start the plugin builds its small C daemon
into `~/.cache/hypr-type-flow`, then starts with `omarchy-shell` on every login.

Manage it like any other Omarchy plugin:

```bash
omarchy plugin list                  # hypr-type-flow should be listed and enabled
omarchy plugin disable hypr-type-flow
omarchy plugin enable  hypr-type-flow
omarchy plugin update  hypr-type-flow
omarchy plugin remove  hypr-type-flow
```

## Requirements

- Omarchy Quattro (4.x) — the plugin ships as a native `service` plugin
- `gcc` (or `clang`) and `make`, used once to build the daemon
- Hyprland 0.40 or newer, with `hyprctl` in `$PATH`

## Check that it works

Open two windows, set a different layout in each, then move focus back and forth:
each window should come back to the layout it had. To see the daemon:

```bash
pgrep -a hypr-type-flow
tail -n 20 ~/.cache/hypr-type-flow/daemon.log
```

If nothing is running, check that a compiler and `make` are installed, then
re-enable the plugin:

```bash
omarchy plugin disable hypr-type-flow
omarchy plugin enable  hypr-type-flow
```

## How it works

```
Plugin.qml  ──starts──▶  run.sh  ──builds once──▶  ~/.cache/hypr-type-flow/hypr-type-flow
                                                        │
                                          listens on Hyprland's .socket2.sock
                                                        │
                                        focus change ──▶ restore that window's layout
                                                     via hyprctl switchxkblayout
```

- `Plugin.qml` — the Omarchy Quattro plugin entry point; starts and restarts the daemon
- `run.sh` — builds the daemon from `src/` when needed, then execs it
- `src/` — the daemon: socket reader, event parser, per-window layout map, `hyprctl` calls
- `manifest.json` — Omarchy plugin manifest

## Uninstall

```bash
omarchy plugin remove hypr-type-flow
rm -rf ~/.cache/hypr-type-flow
```

## License

MIT
