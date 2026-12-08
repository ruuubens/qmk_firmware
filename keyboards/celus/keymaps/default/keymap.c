// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
// Host macOS input source is "German" (mac ISO). This overrides the weak
// ascii_to_*_lut tables in send_string.c so SEND_STRING emits the right
// keycodes for : @ / - _ [ ] { } | ~ \ and for y/z, which are swapped on QWERTZ.
// Include exactly once, in this file only.
#include "keymap_german_mac_iso.h"
#include "sendstring_german_mac_iso.h"
#include "lib/logos.h"
#include "lib/wpm.h"
#include "secrets.h"
// Standard headers for types used in some IDE linters
#include <stdint.h>
#include <stdbool.h>

// Helper to open apps via macOS Spotlight (Cmd+Space -> type -> Enter)
static void open_using_spotlight(const char *name);
// Helper to save string to clipboard
static void save_on_cliboard(const char *str, int strSize);

enum layer_number {
    _QWERTY = 0,
    _LOWER,
    _RAISE,
    _ADJUST,
};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_QWERTY] = {ENCODER_CCW_CW(KC_VOLU, KC_VOLD)},
    [_LOWER]  = {ENCODER_CCW_CW(KC_BRIGHTNESS_UP, KC_BRIGHTNESS_DOWN)},
    [_RAISE]  = {ENCODER_CCW_CW(KC_DOWN, KC_UP)},
    [_ADJUST] = {ENCODER_CCW_CW(KC_NO, KC_NO)},
};
#endif

// Custom keycodes for logo switching functions in logos.h file
enum custom_keycodes {
    LOGO_SWITCH = SAFE_RANGE,
    LOGO_LION,
    LOGO_FLAMENGO,
    LOGO_BAYERN,
    LOGO_RIO,
    LOGO_CELUS,
    LOGO_THEOFFICE,
    LOGO_LUNCH,
    LOGO_TOMORROWLAND,
    LOGO_DJ,
    PASSW_GEN_TYPE,
    BRAVE_OPEN,
    ZOOM_OPEN,
    TXTEDIT_OPEN,
    WIREVPN_OPEN,
    SAFARI_OPEN,
    FIREFOX_OPEN,
    TEAMS_OPEN,
    CALCULATOR_OPEN,
    MONITOR_OPEN,
    AWS_SSO,
    TERMINAL_OPEN,
    SPOTIFY_OPEN,
    VIM_TYPE,
    KUBECTL_TYPE,
    K8SCNTX_TYPE,
    TERRAFORM_TYPE,
    K9S_OPEN,
    GIT_TYPE,
    EDGE_OPEN,
    CODE_OPEN,
    VIM_WQ_TYPE,
    GIT_CLONE_TYPE,
    NOTES_OPEN,
    LOCK_SCREEN,
    APPLE_AI,
    CMD_TAB,
    BITWARDEN_UNLOCK,
    CMD_Q,
    SCREENSHOT,
    K9S_CTX_TYPE,
    K9S_NS_TYPE,
    CMD_SAVE,
    TYPE_EMAIL_WORK,
    TYPE_EMAIL_GMAIL,
    TYPE_EMAIL_DEUTSCH,
    CMD_V,
    CMD_ALL,
    K9S_PODS_TYPE,
    K9S_DEPLOY_TYPE,
    K9S_SVC_TYPE,
    CMD_V_URL,
    K9S_INGRESS_TYPE,
    K9S_EXTERNALSECRET_TYPE,
    K9S_CRONJOB_TYPE,
    K9S_STATEFULSET_TYPE,
    DEUTSCH_TIL,
    DEUTSCH_AT,
    QMK_COMPILE,
    QUESTION_MARK,
    PARENTHESIS_LEFT,
    PARENTHESIS_RIGHT,
    AMPERSAND,
    CIRCUMFLEX,
    MR_REVIEW_TYPE,
};

// Variable to track current logo
static uint8_t current_logo = 0;

// Use this link to search keycodes https://docs.qmk.fm/keycodes

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {/*
                                                               * QWERTY
                                                               * Keyboard Image https://is.gd/MkWasy
                                                               * ┌───┬───┬───┬───┬───┬───┐   ┌───┬───┬───┬───┬───┬───┐
                                                               * │ESC│ 1 │ 2 │ 3 │ 4 │ 5 │   │ 6 │ 7 │ 8 │ 9 │ 0 │MUT│
                                                               * ├───┼───┼───┼───┼───┼───┤   ├───┼───┼───┼───┼───┼───┤
                                                               * │TAB│ Q │ W │ E │ R │ T │   │ Y │ U │ I │ O │ P |BSP│
                                                               * ├───┼───┼───┼───┼───┼───┤   ├───┼───┼───┼───┼───┼───┤
                                                               * │ # │ A │ S │ D │ F │ G │   │ H │ J │ K │ L │ , │ . │
                                                               * ├───┼───┼───┼───┼───┼───┤   ├───┼───┼───┼───┼───┼───┤
                                                               * │SFT│ ` │ Z │ X │ C │ V │   │ B │ N │ M │ + │ ↑ │ - │
                                                               * ├───┼───┼───┼───┼───┴───┼───┼───┴───┼───┼───┼───┼───┤
                                                               * │ ? │Mac│OPT│L1 │  CTRL │SPC│  AAI  │ L2│ ← │ ↓ │ → │
                                                               * └───┴───┴───┴───┴───────┴───┴───────┴───┴───┴───┴───┘
                                                               */
                                                              [_QWERTY] = LAYOUT(KC_ESC, KC_1, KC_2, KC_3, KC_4, KC_5, /* SPACE */ KC_6, KC_7, KC_8, KC_9, KC_0, KC_KB_MUTE, KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T, /* SPACE */ KC_Y, KC_U, KC_I, KC_O, KC_P, KC_BSPC, KC_BSLS, KC_A, KC_S, KC_D, KC_F, KC_G, /* SPACE */ KC_H, KC_J, KC_K, DE_L, KC_COMM, KC_DOT, KC_LSFT, KC_EQUAL, KC_Z, KC_X, KC_C, KC_V, /* SPACE */ KC_B, KC_N, KC_M, KC_RBRC, KC_UP, KC_SLSH, QUESTION_MARK, KC_LGUI, KC_LOPT, MO(1), KC_LCTL, /* SPA */ KC_SPC /* CE */, APPLE_AI, MO(2), KC_LEFT, KC_DOWN, KC_RIGHT),
                                                              /*
                                                               * LOWER
                                                               * ┌───┬───┬───┬───┬───┬───┐   ┌───┬───┬───┬───┬───┬───┐
                                                               * │CEL│FRX│ @ │TMS│VSC│SHT│   │ ê │ & │ * │ ( │ ) │QMK│
                                                               * ├───┼───┼───┼───┼───┼───┤   ├───┼───┼───┼───┼───┼───┤
                                                               * │MCL│VWQ│   │   │RIO│TMS│   │   │   │   │ { │ } │DEL│
                                                               * ├───┼───┼───┼───┼───┼───┤   ├───┼───┼───┼───┼───┼───┤
                                                               * │   │ALL│SAV│   │   │MRR│   │   │   │   │LIO│   │   │
                                                               * ├───┼───┼───┼───┼───┼───┤   ├───┼───┼───┼───┼───┼───┤
                                                               * │SFT│ ~ │MTb│ + │LOK│PST│   │BWU│ ~ │   │   │DEL│ = │
                                                               * ├───┼───┼───┼───┼───┴───┼───┼───┴───┼───┼───┼───┼───┤
                                                               * │ ß │CAP│LUN│   │  Mac  │LGO│ ENTER │   │   │ | │   │
                                                               * └───┴───┴───┴───┴───────┴───┴───────┴───┴───┴───┴───┘
                                                               */
                                                              [_LOWER] = LAYOUT(LOGO_CELUS, FIREFOX_OPEN, DEUTSCH_AT, TEAMS_OPEN, DE_EURO, SCREENSHOT, /* SPACE */ CIRCUMFLEX, DE_BSLS, DE_LBRC, DE_RBRC, KC_NO, QMK_COMPILE,

                                                                                KC_MCTL, VIM_WQ_TYPE, KC_NO, KC_NO, LOGO_RIO, TEAMS_OPEN, /* SPACE */ KC_NO, KC_NO, KC_NO, DE_LCBR, DE_RCBR, KC_DEL,

                                                                                KC_NO, CMD_ALL, CMD_SAVE, KC_NO, KC_NO, MR_REVIEW_TYPE, /* SPACE */ KC_NO, KC_NO, KC_NO, LOGO_LION, KC_NO, KC_NO,

                                                                                KC_LSFT, DEUTSCH_TIL, CMD_TAB, KC_RBRC, LOCK_SCREEN, CODE_OPEN, /* SPACE */ BITWARDEN_UNLOCK, DEUTSCH_TIL, KC_NO, KC_NO, KC_DEL, DE_EQL,

                                                                                KC_MINS, KC_CAPS, LOGO_LUNCH, KC_NO, KC_LGUI, LOGO_SWITCH, KC_ENT, KC_NO, KC_NO, DE_PIPE, KC_NO),
                                                              /*
                                                               * _RAISE
                                                               * ┌───┬───┬───┬───┬───┬───┐   ┌───┬───┬───┬───┬───┬───┐
                                                               * │LOK│SAF│EMW│EMG│EMD│CAL│   │   │   │PWD│K9S│SPO│BOO│
                                                               * ├───┼───┼───┼───┼───┼───┤   ├───┼───┼───┼───┼───┼───┤
                                                               * │AAI│   │   │EXS│   │KXT│   │   │   │IGS│   │POD│DEL│
                                                               * ├───┼───┼───┼───┼───┼───┤   ├───┼───┼───┼───┼───┼───┤
                                                               * │   │AWS│SVC│DPL│STS│GCL│   │   │CRJ│KCT│LOK│   │   │
                                                               * ├───┼───┼───┼───┼───┼───┤   ├───┼───┼───┼───┼───┼───┤
                                                               * │SFT│   │   │   │CTX│MDL│   │BWU│ NS│SPO│   │DEL│ = │
                                                               * ├───┼───┼───┼───┼───┴───┼───┼───┴───┼───┼───┼───┼───┤
                                                               * │   │   │OPT│   │  Mac  │LGO│ ENTER │   │PRV│PLY│NXT│
                                                               * └───┴───┴───┴───┴───────┴───┴───────┴───┴───┴───┴───┘
                                                               */

                                                              [_RAISE] = LAYOUT(LOCK_SCREEN, SAFARI_OPEN, TYPE_EMAIL_WORK, TYPE_EMAIL_GMAIL, TYPE_EMAIL_DEUTSCH, CALCULATOR_OPEN, /* SPACE */ KC_NO, KC_NO, PASSW_GEN_TYPE, K9S_OPEN, SPOTIFY_OPEN, QK_BOOT,

                                                                                APPLE_AI, KC_NO, KC_NO, K9S_EXTERNALSECRET_TYPE, KC_NO, K8SCNTX_TYPE, /* SPACE */ KC_NO, KC_NO, K9S_INGRESS_TYPE, KC_NO, K9S_PODS_TYPE, KC_DEL,

                                                                                KC_NO, AWS_SSO, K9S_SVC_TYPE, K9S_DEPLOY_TYPE, K9S_STATEFULSET_TYPE, GIT_CLONE_TYPE, /* SPACE */ KC_NO, K9S_CRONJOB_TYPE, KUBECTL_TYPE, LOCK_SCREEN, KC_NO, KC_NO,

                                                                                KC_LSFT, KC_NO, KC_NO, KC_NO, K9S_CTX_TYPE, CMD_V_URL, /* SPACE */ BITWARDEN_UNLOCK, K9S_NS_TYPE, SPOTIFY_OPEN, KC_NO, KC_DEL, DE_EQL,

                                                                                KC_NO, KC_NO, KC_LOPT, KC_NO, KC_LGUI, LOGO_SWITCH, KC_ENT, KC_NO, KC_MPRV, KC_MPLY, KC_MNXT),
                                                              /*
                                                               * This layer is not used currently
                                                               * _ADJUST
                                                               * ┌───┬───┬───┬───┬───┬───┐   ┌───┬───┬───┬───┬───┬───┐
                                                               * │   │   │   │   │   │   │   │   │   │   │   │   │   │
                                                               * ├───┼───┼───┼───┼───┼───┤   ├───┼───┼───┼───┼───┼───┤
                                                               * │   │   │   │   │   │   │   │   │   │   │   │   │   │
                                                               * ├───┼───┼───┼───┼───┼───┤   ├───┼───┼───┼───┼───┼───┤
                                                               * │   │   │   │   │   │   │   │   │   │   │   │   │   │
                                                               * ├───┼───┼───┼───┼───┼───┤   ├───┼───┼───┼───┼───┼───┤
                                                               * │   │   │   │   │   │   │   │   │   │   │   │   │   │
                                                               * ├───┼───┼───┼───┼───┴───┼───┼───┴───┼───┼───┼───┼───┤
                                                               * │   │   │   │   │       │   │       │   │   │   │   │
                                                               * └───┴───┴───┴───┴───────┴───┴───────┴───┴───┴───┴───┘
                                                               */
                                                              [_ADJUST] = LAYOUT(KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO)};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case LOGO_SWITCH:
            if (record->event.pressed) {
                current_logo = (current_logo + 1) % 10; // Cycle through 0..9
            }
            break;
        case LOGO_LION:
            if (record->event.pressed) {
                current_logo = 1;
            }
            break;
        case LOGO_FLAMENGO:
            if (record->event.pressed) {
                current_logo = 3;
            }
            break;
        case LOGO_BAYERN:
            if (record->event.pressed) {
                current_logo = 2;
            }
            break;
        case LOGO_RIO:
            if (record->event.pressed) {
                current_logo = 5;
            }
            break;
        case LOGO_CELUS:
            if (record->event.pressed) {
                current_logo = 4;
            }
            break;
        case LOGO_THEOFFICE:
            if (record->event.pressed) {
                current_logo = 7;
            }
            break;
        case LOGO_LUNCH:
            if (record->event.pressed) {
                current_logo = 6;
            }
            break;
        case LOGO_TOMORROWLAND:
            if (record->event.pressed) {
                current_logo = 0;
            }
            break;
        case LOGO_DJ:
            if (record->event.pressed) {
                current_logo = 8;
            }
            break;
        case BRAVE_OPEN:
            if (record->event.pressed) {
                open_using_spotlight("Brave Brow");
            }
            return false;
        case ZOOM_OPEN:
            if (record->event.pressed) {
                open_using_spotlight("Zoom");
            }
            return false;
        case TXTEDIT_OPEN:
            if (record->event.pressed) {
                open_using_spotlight("TextEdit");
            }
            return false;
        case WIREVPN_OPEN:
            if (record->event.pressed) {
                open_using_spotlight("WireGuard");
            }
            return false;
        case SAFARI_OPEN:
            if (record->event.pressed) {
                open_using_spotlight("Safari");
            }
            return false;
        case FIREFOX_OPEN:
            if (record->event.pressed) {
                open_using_spotlight("Firefox");
            }
            return false;
        case TEAMS_OPEN:
            if (record->event.pressed) {
                open_using_spotlight("Microsoft Teams");
            }
            return false;
        case CALCULATOR_OPEN:
            if (record->event.pressed) {
                open_using_spotlight("Calculator");
            }
            return false;
        case MONITOR_OPEN:
            if (record->event.pressed) {
                open_using_spotlight("Monit");
            }
            return false;
        case TERMINAL_OPEN:
            if (record->event.pressed) {
                open_using_spotlight("Terminal");
            }
            return false;
        case SPOTIFY_OPEN:
            if (record->event.pressed) {
                open_using_spotlight("Spotify");
            }
            return false;
        case AWS_SSO:
            if (record->event.pressed) {
                SEND_STRING("aws sso login" SS_TAP(X_ENTER));
            }
            return false;
        case VIM_TYPE:
            if (record->event.pressed) {
                SEND_STRING("vim ");
            }
            return false;
        case KUBECTL_TYPE:
            if (record->event.pressed) {
                SEND_STRING("kubectl ");
            }
            return false;
        case K8SCNTX_TYPE:
            if (record->event.pressed) {
                SEND_STRING("kubectl config use-context site-");
            }
            return false;
        case TERRAFORM_TYPE:
            if (record->event.pressed) {
                SEND_STRING("terraform plan ");
            }
            return false;
        case K9S_OPEN:
            if (record->event.pressed) {
                SEND_STRING("k9s" SS_TAP(X_ENTER));
            }
            return false;
        case GIT_TYPE:
            if (record->event.pressed) {
                SEND_STRING("git commit --amend");
            }
            return false;
        case EDGE_OPEN:
            if (record->event.pressed) {
                open_using_spotlight("Microsoft Edge");
            }
            return false;
        case CODE_OPEN:
            if (record->event.pressed) {
                SEND_STRING("code ." SS_TAP(X_ENTER));
            }
            return false;
        case VIM_WQ_TYPE:
            if (record->event.pressed) {
                SEND_STRING(":wq");
            }
            return false;
        case GIT_CLONE_TYPE:
            if (record->event.pressed) {
                SEND_STRING("git clone ");
                wait_ms(50);
                SEND_STRING(SS_LGUI("v"));
                SEND_STRING(SS_TAP(X_ENTER));
            }
            return false;
        case NOTES_OPEN:
            if (record->event.pressed) {
                open_using_spotlight("Notes");
            }
            return false;
            // Lock screen (macOS) using Control-Command-Q: Immediately lock your screen
        case LOCK_SCREEN:
            if (record->event.pressed) {
                SEND_STRING(SS_LCTL(SS_LGUI("q")));
            }
            return false;
            // Open Spotlight (Cmd+Space) and type a space
        case APPLE_AI:
            if (record->event.pressed) {
                open_using_spotlight(" ");
            }
            return false;
            // Random password generator makes random 23 characters
        case PASSW_GEN_TYPE:
            if (record->event.pressed) {
                {
                    static bool seeded = false;
                    if (!seeded) {
                        srand(timer_read()); // simple seed
                        seeded = true;
                    }
                    static const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
                    char              pw[24]; // 23 chars + null
                    for (uint8_t i = 0; i < 23; i++) {
                        pw[i] = charset[rand() % (sizeof(charset) - 1)];
                    }
                    pw[23] = '\0';
                    save_on_cliboard(pw, 23);
                    send_string(pw); // types the password
                    current_logo = 9;
                }
            }
            return false;
        case CMD_TAB:
            if (record->event.pressed) {
                register_code(KC_LGUI);
                tap_code(KC_TAB);
                unregister_code(KC_LGUI);
            }
            return false;
        // in the browser bitwarden shortcut to unlock is Cmd+Shift+L
        case BITWARDEN_UNLOCK:
            if (record->event.pressed) {
                SEND_STRING(SS_LGUI(SS_LSFT("l")));
            }
            return false;
        // Cmd+Q to quit apps on macOS
        case CMD_Q:
            if (record->event.pressed) {
                SEND_STRING(SS_LGUI("q"));
            }
            return false;
        // Screenshot on macOS Cmd+Shift+5
        case SCREENSHOT:
            if (record->event.pressed) {
                SEND_STRING(SS_LGUI(SS_LSFT("5")));
            }
            return false;
        case K9S_CTX_TYPE:
            if (record->event.pressed) {
                SEND_STRING(":ctx" SS_TAP(X_ENTER));
            }
            return false;
        case K9S_NS_TYPE:
            if (record->event.pressed) {
                SEND_STRING(":ns" SS_TAP(X_ENTER));
            }
            return false;
        case K9S_INGRESS_TYPE:
            if (record->event.pressed) {
                SEND_STRING(":ingressroute" SS_TAP(X_ENTER));
            }
            return false;
        case CMD_SAVE:
            if (record->event.pressed) {
                SEND_STRING(SS_LGUI("s"));
            }
            return false;
        case TYPE_EMAIL_WORK:
            if (record->event.pressed) {
                SEND_STRING(EMAIL_WORK);
            }
            return false;
        case TYPE_EMAIL_GMAIL:
            if (record->event.pressed) {
                SEND_STRING(EMAIL_GMAIL);
            }
            return false;
        case TYPE_EMAIL_DEUTSCH:
            if (record->event.pressed) {
                SEND_STRING(EMAIL_DEUTSCH);
            }
            return false;
        case CMD_V:
            if (record->event.pressed) {
                SEND_STRING(SS_LGUI("v"));
            }
            return false;
        case CMD_ALL:
            if (record->event.pressed) {
                SEND_STRING(SS_LGUI("a"));
                wait_ms(200);
                SEND_STRING(SS_LGUI("c"));
            }
            return false;
        case K9S_PODS_TYPE:
            if (record->event.pressed) {
                SEND_STRING(":pods" SS_TAP(X_ENTER));
            }
            return false;
        case K9S_DEPLOY_TYPE:
            if (record->event.pressed) {
                SEND_STRING(":deployments" SS_TAP(X_ENTER));
            }
            return false;
        case K9S_SVC_TYPE:
            if (record->event.pressed) {
                SEND_STRING(":services" SS_TAP(X_ENTER));
            }
            return false;
        // This is a CMD + v but pastes in url markdown format [url](url) and pastes content between the parentheses
        case CMD_V_URL:
            if (record->event.pressed) {
                SEND_STRING("[link here](");
                wait_ms(50);
                SEND_STRING(SS_LGUI("v"));
                wait_ms(50);
                SEND_STRING(")");
            }
            return false;
        case MR_REVIEW_TYPE:
            if (record->event.pressed) {
                SEND_STRING("/galaxian-explosion ");
                wait_ms(50);
                SEND_STRING(SS_LGUI("v"));
            }
            return false;
        case K9S_EXTERNALSECRET_TYPE:
            if (record->event.pressed) {
                SEND_STRING(":externalsecrets" SS_TAP(X_ENTER));
            }
            return false;
        case K9S_CRONJOB_TYPE:
            if (record->event.pressed) {
                SEND_STRING(":cronjobs" SS_TAP(X_ENTER));
            }
            return false;
        case K9S_STATEFULSET_TYPE:
            if (record->event.pressed) {
                SEND_STRING(":statefulsets" SS_TAP(X_ENTER));
            }
            return false;
        // macOS German layout only: Option+N is a dead tilde, space commits it
        case DEUTSCH_TIL:
            if (record->event.pressed) {
                SEND_STRING("/Users/user/");
            }
            return false;
        // macOS German layout only: Option+L types @
        case DEUTSCH_AT:
            if (record->event.pressed) {
                SEND_STRING(SS_LALT("l"));
            }
            return false;
        case QMK_COMPILE:
            if (record->event.pressed) {
                SEND_STRING("qmk compile -kb celus -km default" SS_TAP(X_ENTER));
            }
            return false;
        case QUESTION_MARK:
            if (record->event.pressed) {
                SEND_STRING("?");
            }
            return false;
        case PARENTHESIS_LEFT:
            if (record->event.pressed) {
                SEND_STRING("(");
            }
            return false;
        case PARENTHESIS_RIGHT:
            if (record->event.pressed) {
                SEND_STRING(")");
            }
            return false;
        case AMPERSAND:
            if (record->event.pressed) {
                SEND_STRING("&");
            }
            return false;
        case CIRCUMFLEX:
            if (record->event.pressed) {
                tap_code(KC_NUBS); // macOS swaps GRV/NUBS on ISO: this is the ^ key
                tap_code(DE_E);
            }
            return false;
    }
    return true;
}

// macOS: Open Spotlight, type NAME, press Enter
static void open_using_spotlight(const char *name) {
    tap_code16(G(KC_SPC));
    wait_ms(200);
    send_string_with_delay(name, 0);
    // Enter not working with tap_code16 for some reason since MacOS 26
    // tap_code(KC_ENTER);
}

static void save_on_cliboard(const char *str, int strSize) {
    // Note: Cannot copy to clipboard from keyboard firmware.
    // The keyboard runs on a microcontroller, not macOS.
    // use sendstring to write after write use shift arrow 23 times to select all and then copy to clipboard
    send_string_with_delay(str, 0);
    for (int i = 0; i < strSize; i++) {
        tap_code16(S(KC_LEFT));
    }
    tap_code16(G(KC_C)); // Cmd+C to copy on macOS
}

bool oled_task_user(void) {
    // Show layer-specific images; on base layer, honor the selected current_logo
    uint8_t layer = get_highest_layer(layer_state);
    if (layer == _QWERTY) {
        switch (current_logo) {
            case 0:
                render_tomorrowland();
                break;
            case 1:
                render_lion();
                break;
            case 2:
                render_bayern();
                break;
            case 3:
                render_flamengo();
                break;
            case 4:
                render_celus();
                break;
            case 5:
                render_rio();
                break;
            case 6:
                render_lunch();
                break;
            case 7:
                render_theoffice();
                break;
            case 8:
                render_dj();
                break;
            case 9:
                render_passwgen();
                break;
            default:
                render_tomorrowland();
                break;
        }
    } else {
        switch (layer) {
            case _LOWER:
                render_lower();
                break;
            case _RAISE:
                render_raise();
                break;
            case _ADJUST:
                render_rio();
                break;
            default:
                render_celus();
                break;
        }
    }
    return false;
}
