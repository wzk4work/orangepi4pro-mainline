#!/usr/bin/env bash
set -euo pipefail

# Download official Imagination PowerVR BXM-4-64 (BVNC 36.56.104.183) firmware
# from upstream imagination/linux-firmware and verify SHA256.

FW_NAME="rogue_36.56.104.183_v1.fw"
FW_URL="https://gitlab.freedesktop.org/imagination/linux-firmware/-/raw/powervr/powervr/${FW_NAME}"
EXPECTED_SHA256="1db1c399c17401d1f79d46c880db81c724d748c784d4639433b076aba2f9c0d2"
DEST_DIR="${1:-/lib/firmware/powervr}"

TMP_FILE="$(mktemp)"
trap 'rm -f "$TMP_FILE"' EXIT

echo "Downloading ${FW_NAME} from upstream imagination/linux-firmware..."
curl -fL --retry 3 -o "$TMP_FILE" "$FW_URL"

ACTUAL_SHA256="$(sha256sum "$TMP_FILE" | awk '{print $1}')"
if [ "$ACTUAL_SHA256" != "$EXPECTED_SHA256" ]; then
    echo "ERROR: SHA256 mismatch!" >&2
    echo "  Expected: $EXPECTED_SHA256" >&2
    echo "  Actual:   $ACTUAL_SHA256" >&2
    exit 1
fi

echo "SHA256 verified OK: $ACTUAL_SHA256"
if [ -w "$DEST_DIR" ] || [ ! -e "$DEST_DIR" -a -w "$(dirname "$DEST_DIR")" ]; then
    mkdir -p "$DEST_DIR"
    install -m 0644 "$TMP_FILE" "$DEST_DIR/$FW_NAME"
else
    sudo mkdir -p "$DEST_DIR"
    sudo install -m 0644 "$TMP_FILE" "$DEST_DIR/$FW_NAME"
fi
echo "Installed to ${DEST_DIR}/${FW_NAME}"
