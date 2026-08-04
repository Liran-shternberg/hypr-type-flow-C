#!/usr/bin/env bash
set -euo pipefail

BINDIR="$HOME/.local/bin"
AUTOSTART_FILE="$HOME/.config/hypr/autostart.conf"

if [[ "${1:-}" == "--uninstall" ]]; then
  rm -f "$BINDIR/hypr-type-flow"
  if [[ -f "$AUTOSTART_FILE" ]]; then
    grep -vxF -e "exec-once = $BINDIR/hypr-type-flow" -e 'exec-once = hypr-type-flow' "$AUTOSTART_FILE" >"$AUTOSTART_FILE.tmp" || true
    mv "$AUTOSTART_FILE.tmp" "$AUTOSTART_FILE"
  fi
  echo "Removed $BINDIR/hypr-type-flow"
  echo "Removed autostart line from $AUTOSTART_FILE"
  exit 0
fi

# build
make

# install
mkdir -p "$BINDIR"
cp hypr-type-flow "$BINDIR/hypr-type-flow"

# register autostart -- only if the file already exists and is sourced by the user's config
if [[ ! -f "$AUTOSTART_FILE" ]]; then
  echo "error: $AUTOSTART_FILE not found." >&2
  echo "This installer expects an existing autostart.conf sourced from your hyprland.conf." >&2
  echo "Add 'exec-once = hypr-type-flow' to your Hyprland autostart config manually, then re-run." >&2
  exit 1
fi

grep -qxF "exec-once = $BINDIR/hypr-type-flow" "$AUTOSTART_FILE" ||
  echo "exec-once = $BINDIR/hypr-type-flow" >>"$AUTOSTART_FILE"

echo "Installed to $BINDIR/hypr-type-flow"
echo "Added to $AUTOSTART_FILE (will start on next Hyprland login)"
