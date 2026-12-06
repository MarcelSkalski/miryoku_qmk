// Clipboard keys that work on macOS, Windows and Linux.
//
// With MIRYOKU_CLIPBOARD = FUN the Miryoku clipboard keys (U_UND, U_CUT, U_CPY,
// U_PST, U_RDO) are KC_UNDO, KC_CUT, KC_COPY, KC_PSTE and KC_AGIN. They are
// replaced here by the shortcut of the host OS:
//
//              macOS   Windows   Linux
//   Undo       ⌘Z      Ctrl+Z    Ctrl+Z
//   Redo       ⇧⌘Z     Ctrl+Y    Ctrl+Shift+Z
//   Cut        ⌘X      Ctrl+X    Shift+Del
//   Copy       ⌘C      Ctrl+C    Ctrl+Ins
//   Paste      ⌘V      Ctrl+V    Shift+Ins
//
// The host counts as macOS when the keyboard-overlay app has said so (see
// miryoku_overlay.c) or when QMK's OS detection reports macOS/iOS. Anything
// not detected as macOS or Linux gets the Windows shortcuts.

#include QMK_KEYBOARD_H
#include "os_detection.h"
#include "miryoku_overlay.h"

typedef enum { HOST_MAC, HOST_WINDOWS, HOST_LINUX } clipboard_host_t;

static clipboard_host_t clipboard_host(void) {
    if (ovl_host_is_mac()) {
        return HOST_MAC;
    }
    switch (detected_host_os()) {
        case OS_MACOS:
        case OS_IOS:
            return HOST_MAC;
        case OS_LINUX:
            return HOST_LINUX;
        default:
            return HOST_WINDOWS;
    }
}

static uint16_t clipboard_shortcut(uint16_t keycode, clipboard_host_t host) {
    switch (keycode) {
        case KC_UNDO:
            return host == HOST_MAC ? G(KC_Z) : C(KC_Z);
        case KC_AGIN:
            return host == HOST_MAC ? G(S(KC_Z)) : host == HOST_LINUX ? C(S(KC_Z)) : C(KC_Y);
        case KC_CUT:
            return host == HOST_MAC ? G(KC_X) : host == HOST_LINUX ? S(KC_DEL) : C(KC_X);
        case KC_COPY:
            return host == HOST_MAC ? G(KC_C) : host == HOST_LINUX ? C(KC_INS) : C(KC_C);
        case KC_PSTE:
            return host == HOST_MAC ? G(KC_V) : host == HOST_LINUX ? S(KC_INS) : C(KC_V);
        default:
            return KC_NO;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    uint16_t shortcut = clipboard_shortcut(keycode, clipboard_host());
    if (shortcut == KC_NO) {
        return true;
    }
    if (record->event.pressed) {
        tap_code16(shortcut);
    }
    return false;
}
