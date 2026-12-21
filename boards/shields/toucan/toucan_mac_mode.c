/*
 * Toucan2: Mac-Modus an das Bluetooth-Profil koppeln.
 *
 * Ist Profil TOUCAN_MAC_PROFILE aktiv, wird die Ebene L_MAC eingeschaltet,
 * auf allen anderen Profilen ausgeschaltet. Das passiert
 *  - bei jedem Profilwechsel (&bt BT_SEL, BT_NXT/BT_PRV, ZMK Studio),
 *  - wenn sich das aktive Profil verbindet oder trennt,
 *  - und einmal kurz nach dem Start, weil Ebenen einen Neustart nicht
 *    ueberleben, das gewaehlte Profil aber schon.
 *
 * Laeuft nur auf der linken Haelfte (Central), dort liegt die Keymap.
 */

#include <zephyr/kernel.h>
#include <zephyr/init.h>
#include <zephyr/logging/log.h>

#include <zmk/ble.h>
#include <zmk/keymap.h>
#include <zmk/event_manager.h>
#include <zmk/events/ble_active_profile_changed.h>

#include "toucan_layers.h"

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

static void toucan_mac_mode_apply(int profile_index) {
    if (profile_index == TOUCAN_MAC_PROFILE) {
        if (!zmk_keymap_layer_active(L_MAC)) {
            LOG_INF("Profil %d: Mac-Modus an", profile_index);
            zmk_keymap_layer_activate(L_MAC);
        }
    } else if (zmk_keymap_layer_active(L_MAC)) {
        LOG_INF("Profil %d: Mac-Modus aus", profile_index);
        zmk_keymap_layer_deactivate(L_MAC);
    }
}

static int toucan_mac_mode_listener(const zmk_event_t *eh) {
    const struct zmk_ble_active_profile_changed *ev = as_zmk_ble_active_profile_changed(eh);
    if (ev != NULL) {
        toucan_mac_mode_apply(ev->index);
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(toucan_mac_mode, toucan_mac_mode_listener);
ZMK_SUBSCRIPTION(toucan_mac_mode, zmk_ble_active_profile_changed);

/* Nach dem Start: warten, bis main() die Einstellungen (aktives Profil) geladen hat. */
static void toucan_mac_mode_boot_cb(struct k_work *work) {
    toucan_mac_mode_apply(zmk_ble_active_profile_index());
}

static K_WORK_DELAYABLE_DEFINE(toucan_mac_mode_boot_work, toucan_mac_mode_boot_cb);

static int toucan_mac_mode_init(void) {
    k_work_schedule(&toucan_mac_mode_boot_work, K_SECONDS(2));
    return 0;
}

SYS_INIT(toucan_mac_mode_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);
