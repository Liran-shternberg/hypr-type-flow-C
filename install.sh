#!/usr/bin/env bash
# install.sh - hypr-type-flow installer
# Usage: sudo ./install.sh          # system install (/usr/local/bin)
#        PREFIX=~/.local ./install.sh  # user install (~/.local/bin)
#        ./install.sh --uninstall    # remove

set -euo pipefail

PREFIX="${PREFIX:-/usr/local}"
BINDIR="${PREFIX}/bin"
AUTOSTART_FILE="${HOME}/.config/hypr/autostart.conf"

usage() {
  cat <<EOF
hypr-type-flow installer

Usage:
  sudo ./install.sh              # system-wide (default)
  PREFIX=~/.local ./install.sh   # user-local
  ./install.sh --uninstall       # remove everything
EOF
}

build() {
  echo "Building..."
  make clean && make
}

install_binary() {
  echo "Installing binary to ${BINDIR}..."
  install -d "${BINDIR}"
  install -m755 hypr-type-flow "${BINDIR}/hypr-type-flow"
}

setup_autostart() {
  echo "Configuring Hyprland autostart..."
  mkdir -p "$(dirname "${AUTOSTART_FILE}")"
  grep -qxF 'exec-once = hypr-type-flow' "${AUTOSTART_FILE}" 2>/dev/null || \
    echo 'exec-once = hypr-type-flow' >> "${AUTOSTART_FILE}"
}

uninstall() {
  echo "Uninstalling..."
  rm -f "${BINDIR}/hypr-type-flow"
  if [[ -f "${AUTOSTART_FILE}" ]]; then
    sed -i '/^exec-once = hypr-type-flow$/d' "${AUTOSTART_FILE}"
  fi
}

main() {
  case "${1:-}" in
    --uninstall) uninstall; exit 0 ;;
    -h|--help) usage; exit 0 ;;
  esac

  build
  install_binary
  setup_autostart

  echo "Done. hypr-type-flow will start automatically on next Hyprland session."
  echo "Run 'hypr-type-flow' manually to start now."
}

main "$@"