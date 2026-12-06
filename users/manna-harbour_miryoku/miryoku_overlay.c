// Miryoku overlay: reports the active layer to the host over Raw HID,
// so a desktop overlay can show the keys of the layer being held.
//
// Protocol (32-byte Raw HID reports, usage page 0xFF60, usage 0x61):
//   byte 0-1  magic 'M' 'O'
//   byte 2    protocol version (1)
//   byte 3    command
//
//   host -> keyboard  OVL_CMD_HELLO (0x01): heartbeat, also requests the current state
//     byte 4     host OS (OVL_HOST_MACOS = 1), used by miryoku_clipboard.c
//   keyboard -> host  OVL_CMD_STATE (0x02):
//     byte 4-7   layer_state          (uint32, little endian)
//     byte 8-11  default_layer_state  (uint32, little endian)
//     byte 12    highest active layer
//
// The keyboard only sends while the host has sent a heartbeat within the last
// OVL_HOST_TIMEOUT ms. Without a listener, LUFA waits up to ~10 ms for the host
// to collect a report, which would delay key processing.

#include QMK_KEYBOARD_H
#include "raw_hid.h"
#include "miryoku_overlay.h"

#define OVL_REPORT_SIZE 32
#define OVL_MAGIC_0 'M'
#define OVL_MAGIC_1 'O'
#define OVL_VERSION 1
#define OVL_CMD_HELLO 0x01
#define OVL_CMD_STATE 0x02
#define OVL_HOST_TIMEOUT 3000
#define OVL_HOST_MACOS 1

static bool     ovl_host_seen = false;
static uint32_t ovl_host_last = 0;
static bool     ovl_mac       = false;

bool ovl_host_is_mac(void) {
    return ovl_mac;
}

static bool ovl_host_listening(void) {
    return ovl_host_seen && timer_elapsed32(ovl_host_last) < OVL_HOST_TIMEOUT;
}

static void ovl_put_u32(uint8_t *buf, uint32_t value) {
    buf[0] = value & 0xFF;
    buf[1] = (value >> 8) & 0xFF;
    buf[2] = (value >> 16) & 0xFF;
    buf[3] = (value >> 24) & 0xFF;
}

static void ovl_send_state(layer_state_t state, layer_state_t default_state) {
    uint8_t buf[OVL_REPORT_SIZE] = {0};
    buf[0] = OVL_MAGIC_0;
    buf[1] = OVL_MAGIC_1;
    buf[2] = OVL_VERSION;
    buf[3] = OVL_CMD_STATE;
    ovl_put_u32(&buf[4], (uint32_t)state);
    ovl_put_u32(&buf[8], (uint32_t)default_state);
    buf[12] = get_highest_layer(state | default_state);
    raw_hid_send(buf, sizeof(buf));
}

layer_state_t layer_state_set_user(layer_state_t state) {
    if (ovl_host_listening()) {
        ovl_send_state(state, default_layer_state);
    }
    return state;
}

layer_state_t default_layer_state_set_user(layer_state_t state) {
    if (ovl_host_listening()) {
        ovl_send_state(layer_state, state);
    }
    return state;
}

void raw_hid_receive(uint8_t *data, uint8_t length) {
    if (length < 4 || data[0] != OVL_MAGIC_0 || data[1] != OVL_MAGIC_1) {
        return;
    }
    if (data[3] == OVL_CMD_HELLO) {
        ovl_host_seen = true;
        ovl_host_last = timer_read32();
        if (length > 4 && data[4] == OVL_HOST_MACOS) {
            ovl_mac = true;
        }
        ovl_send_state(layer_state, default_layer_state);
    }
}
