#!/bin/sh
set -e

SRC_DIR="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
CACHE_DIR="${XDG_CACHE_HOME:-$HOME/.cache}/hypr-type-flow"
OBJ_DIR="$CACHE_DIR/obj"
BIN="$CACHE_DIR/hypr-type-flow"

mkdir -p "$CACHE_DIR"

needs_build=0
if [ ! -x "$BIN" ]; then
  needs_build=1
elif find "$SRC_DIR/src" "$SRC_DIR/include" -type f -newer "$BIN" -print -quit 2>/dev/null | grep -q .; then
  needs_build=1
fi

if [ "$needs_build" -eq 1 ]; then
  make -C "$SRC_DIR" \
    TARGET="$BIN" \
    OBJDIR="$OBJ_DIR" \
    CFLAGS="-Wall -Wextra -O2 -std=c11 -I $SRC_DIR/include" \
    >/dev/null
fi

exec "$BIN" 2>&1 | logger -t hypr-type-flow