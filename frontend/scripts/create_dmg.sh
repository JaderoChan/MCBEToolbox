#!/usr/bin/env bash

# AIGO: AI-Generated Only

CREATE_DMG_EXECUTABLE="$1"
APP_NAME="$2"
ICONS_FILE="$3"
APP_PATH="$4"
OUTPUT_DIR="$5"
OUTPUT_BASE_FILENAME="$6"

mkdir -p "${OUTPUT_DIR}"

"${CREATE_DMG_EXECUTABLE}" \
  --volname "${APP_NAME}" \
  --window-pos 400 200 \
  --window-size 600 400 \
  --icon-size 125 \
  --volicon "${ICONS_FILE}" \
  --icon "${APP_NAME}.app" 125 150 \
  --app-drop-link 475 150 \
  "${OUTPUT_DIR}/${OUTPUT_BASE_FILENAME}.dmg" \
  "${APP_PATH}"
