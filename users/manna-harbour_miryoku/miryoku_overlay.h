#pragma once

#include <stdbool.h>

// True once the keyboard-overlay app has reported that it runs on macOS.
// Stays set until the keyboard is unplugged.
bool ovl_host_is_mac(void);
