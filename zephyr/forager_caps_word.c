// SPDX-License-Identifier: MIT
#include <zmk/events/keycode_state_changed.h>

#define BOTH_SHIFTS (MOD_LSFT | MOD_RSFT)

static int forager_caps_word(const zmk_event_t *event) {
    static zmk_mod_flags_t mods;
    static bool active;
    struct zmk_keycode_state_changed *ev = as_zmk_keycode_state_changed(event);
    if (!ev || ev->usage_page != HID_USAGE_KEY) {
        return ZMK_EV_EVENT_BUBBLE;
    }

    // Only resolved holds produce Shift keycodes. Tapping F/J never arms Caps Word.
    if (is_mod(ev->usage_page, ev->keycode)) {
        zmk_mod_flags_t mod = BIT(ev->keycode - HID_USAGE_KEY_KEYBOARD_LEFTCONTROL);
        if (!ev->state) {
            mods &= ~mod;
        } else {
            mods |= mod;
            if (mods == BOTH_SHIFTS) {
                active = true;
            } else if (mods & ~BOTH_SHIFTS) {
                active = false; // Don't add Shift to shortcuts.
            }
        }
        return ZMK_EV_EVENT_BUBBLE;
    }

    if (!active || !ev->state) {
        return ZMK_EV_EVENT_BUBBLE;
    }

    // QMK-style identifiers: foo-bar2 -> FOO_BAR2. Shift only this keystroke.
    uint32_t key = ZMK_HID_USAGE(ev->usage_page, ev->keycode);
    if ((key >= A && key <= Z) || key == MINUS) {
        ev->implicit_modifiers |= MOD_LSFT;
    } else if (key != BACKSPACE && key != DELETE) {
        active = key >= NUMBER_1 && key <= NUMBER_0 && !ev->implicit_modifiers;
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(forager_caps_word, forager_caps_word);
ZMK_SUBSCRIPTION(forager_caps_word, zmk_keycode_state_changed);
