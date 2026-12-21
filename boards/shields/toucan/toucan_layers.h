/*
 * Ebenen-Nummern der Toucan2-Keymap (config/toucan.keymap).
 *
 * Wird von toucan.dtsi (Trackpad), toucan_mac_mode.c (Mac-Modus) und, weil
 * die Shield-Overlays vor der Keymap eingelesen werden, auch von der Keymap
 * benutzt. Reihenfolge = Reihenfolge der Ebenen in der Keymap.
 *
 * Jede Mac-Ebene liegt direkt ueber ihrer Windows-Ebene und enthaelt nur die
 * Tasten, die unter macOS anders sein muessen (sonst &trans).
 */

#pragma once

#define L_QWERTZ 0
#define L_MAC 1        /* Mac-Basis: Strg <-> Cmd getauscht */
#define L_NUMBER 2
#define L_MAC_NUMBER 3 /* aktiv bei MAC + NUMBER */
#define L_SYMBOL 4
#define L_MAC_SYMBOL 5 /* aktiv bei MAC + SYMBOL */
#define L_EXTRA1 6
#define L_MAC_EXTRA1 7 /* aktiv bei MAC + EXTRA 1 */
#define L_MOUSE 8
#define L_SYSTEM 9

/* Bluetooth-Profil (0-basiert, wie &bt BT_SEL n), auf dem der Mac-Modus gilt */
#define TOUCAN_MAC_PROFILE 2
