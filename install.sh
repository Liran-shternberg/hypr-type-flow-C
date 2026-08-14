#!/usr/bin/env bash
set -euo pipefail

BINDIR="$HOME/.local/bin"
AUTOSTART_CONF="$HOME/.config/hypr/autostart.conf"
AUTOSTART_LUA="$HOME/.config/hypr/autostart.lua"

# New Omarchy 4 registers autostart via a Lua config:
#   ~/.config/hypr/autostart.lua  ->  o.launch_on_start("<command>")
# Legacy Omarchy / plain Hyprland used:
#   ~/.config/hypr/autostart.conf ->  exec-once = <command>

CONF_LINE="exec-once = $BINDIR/hypr-type-flow"
LUA_LINE="o.launch_on_start(\"$BINDIR/hypr-type-flow\")"

if [[ "${1:-}" == "--uninstall" ]]; then
  rm -f "$BINDIR/hypr-type-flow"

  if [[ -f "$AUTOSTART_LUA" ]]; then
    grep -vxF "$LUA_LINE" "$AUTOSTART_LUA" >"$AUTOSTART_LUA.tmp" || true
    mv "$AUTOSTART_LUA.tmp" "$AUTOSTART_LUA"
    echo "Removed autostart line from $AUTOSTART_LUA"
  fi

  if [[ -f "$AUTOSTART_CONF" ]]; then
    grep -vxF -e "$CONF_LINE" -e 'exec-once = hypr-type-flow' "$AUTOSTART_CONF" >"$AUTOSTART_CONF.tmp" || true
    mv "$AUTOSTART_CONF.tmp" "$AUTOSTART_CONF"
    echo "Removed autostart line from $AUTOSTART_CONF"
  fi

  echo "Removed $BINDIR/hypr-type-flow"
  exit 0
fi

# build
make

# install
mkdir -p "$BINDIR"
cp hypr-type-flow "$BINDIR/hypr-type-flow"

# register autostart -- prefer the new Omarchy Lua config, fall back to the legacy conf
if [[ -f "$AUTOSTART_LUA" ]]; then
  grep -qxF "$LUA_LINE" "$AUTOSTART_LUA" ||
    echo "$LUA_LINE" >>"$AUTOSTART_LUA"
  echo "Installed to $BINDIR/hypr-type-flow"
  echo "Added to $AUTOSTART_LUA"
  echo
  echo
  echo -e "\e[1;33m(will start on next Hyprland login)\e[0m"
  exit 0
fi

if [[ -f "$AUTOSTART_CONF" ]]; then
  grep -qxF "$CONF_LINE" "$AUTOSTART_CONF" ||
    echo "$CONF_LINE" >>"$AUTOSTART_CONF"
  echo "Installed to $BINDIR/hypr-type-flow"
  echo "Added to $AUTOSTART_CONF"
  echo
  echo
  echo -e "\e[1;33m(will start on next Hyprland login)\e[0m"
  exit 0
fi

echo "error: neither $AUTOSTART_LUA nor $AUTOSTART_CONF was found." >&2
echo "Omarchy 4: add 'o.launch_on_start(\"$BINDIR/hypr-type-flow\")' to $AUTOSTART_LUA." >&2
echo "Legacy:     add 'exec-once = $BINDIR/hypr-type-flow' to $AUTOSTART_CONF." >&2
echo "Then re-run." >&2
exit 1
