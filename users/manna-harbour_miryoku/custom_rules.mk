# Copyright 2019 Manna Harbour
# https://github.com/manna-harbour/miryoku


# Report the active layer to the keyboard-overlay app over Raw HID
RAW_ENABLE = yes
SRC += miryoku_overlay.c

# Clipboard keys follow the host OS (macOS, Windows, Linux), see miryoku_clipboard.c
MIRYOKU_CLIPBOARD = FUN
OS_DETECTION_ENABLE = yes
SRC += miryoku_clipboard.c
