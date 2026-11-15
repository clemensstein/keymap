/*
 * Toucan2 (linke Haelfte): 2M-Funkmodus nur zur rechten Haelfte.
 *
 * Die Verbindung zum PC soll auf 1M bleiben, weil 2M mit dem Intel/Realtek-
 * Bluetooth-Chip unter Windows Probleme gemacht hat. Zwischen den Haelften
 * (beide nRF52840) halbiert 2M die Funkzeit pro Paket, dadurch fallen
 * seltener Funkfenster aus.
 *
 * ZMK erzwingt CONFIG_BT_AUTO_PHY_UPDATE (select in app/src/split/Kconfig).
 * Zephyr fordert damit direkt nach dem Verbindungsaufbau auf jeder Verbindung
 * 2M an, auch zum PC. Deshalb wird hier nach jedem PHY-Wechsel nachgesteuert:
 * PC-Verbindung zurueck auf 1M, Verbindung zur rechten Haelfte auf 2M.
 */

#include <zephyr/kernel.h>
#include <zephyr/init.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/hci.h>
#include <zephyr/logging/log.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

/* Hoechstens so viele Korrekturen pro Verbindung, falls die Gegenseite ablehnt */
#define MAX_PHY_FIXES 3

/*
 * Nach den PHY-Wechseln das kurze Intervall zum PC erneut anfragen
 * (6 x 1,25 ms = 7,5 ms, wie CONFIG_BT_PERIPHERAL_PREF_*). Ueberschneidet sich
 * die automatische Anfrage mit einem PHY-Wechsel, bleibt Windows sonst bei
 * 15 ms. Die Messung hat genau das gezeigt.
 */
#define HOST_INTERVAL 6
#define HOST_LATENCY 30
#define HOST_TIMEOUT 400
#define MAX_PARAM_REQUESTS 3

static uint8_t phy_fixes[CONFIG_BT_MAX_CONN];

static struct bt_conn *host_conn;
static uint8_t param_requests;

static void host_params_work_cb(struct k_work *work) {
    struct bt_conn_info info;

    if (host_conn == NULL || bt_conn_get_info(host_conn, &info) != 0 ||
        info.le.interval <= HOST_INTERVAL || param_requests >= MAX_PARAM_REQUESTS) {
        return;
    }
    param_requests++;

    int ret = bt_conn_le_param_update(
        host_conn, BT_LE_CONN_PARAM(HOST_INTERVAL, HOST_INTERVAL, HOST_LATENCY, HOST_TIMEOUT));
    LOG_INF("PC-Intervall %u (x1,25 ms), fordere 7,5 ms an: %d", info.le.interval, ret);
}

static K_WORK_DELAYABLE_DEFINE(host_params_work, host_params_work_cb);

static bool is_split_link(struct bt_conn *conn) {
    struct bt_conn_info info;

    if (bt_conn_get_info(conn, &info) != 0 || info.type != BT_CONN_TYPE_LE) {
        return false;
    }
    /* Central = Verbindung zur rechten Haelfte, Peripheral = Verbindung zum PC */
    return info.role == BT_CONN_ROLE_CENTRAL;
}

static void request_phy(struct bt_conn *conn, bool split) {
    uint8_t *fixes = &phy_fixes[bt_conn_index(conn)];

    if (*fixes >= MAX_PHY_FIXES) {
        return;
    }
    (*fixes)++;

    int ret = bt_conn_le_phy_update(conn, split ? BT_CONN_LE_PHY_PARAM_2M
                                                : BT_CONN_LE_PHY_PARAM_1M);
    if (ret) {
        LOG_WRN("PHY-Update (%s) fehlgeschlagen: %d", split ? "Split 2M" : "PC 1M", ret);
    }
}

static void toucan_phy_connected(struct bt_conn *conn, uint8_t err) {
    if (err) {
        return;
    }
    phy_fixes[bt_conn_index(conn)] = 0;

    bool split = is_split_link(conn);
    if (!split) {
        if (host_conn != NULL) {
            bt_conn_unref(host_conn);
        }
        host_conn = bt_conn_ref(conn);
        param_requests = 0;
        /* Fallback, falls kein PHY-Wechsel gemeldet wird */
        k_work_reschedule(&host_params_work, K_SECONDS(3));
    }

    /* Bevorzugung je Verbindung setzen; das automatische 2M von Zephyr folgt
     * danach und wird in toucan_phy_updated() korrigiert. */
    request_phy(conn, split);
}

static void toucan_phy_disconnected(struct bt_conn *conn, uint8_t reason) {
    if (conn == host_conn) {
        k_work_cancel_delayable(&host_params_work);
        bt_conn_unref(host_conn);
        host_conn = NULL;
    }
}

static void toucan_phy_updated(struct bt_conn *conn, struct bt_conn_le_phy_info *phy) {
    bool split = is_split_link(conn);
    uint8_t want = split ? BT_GAP_LE_PHY_2M : BT_GAP_LE_PHY_1M;

    LOG_INF("PHY %s: tx %u rx %u", split ? "Split" : "PC", phy->tx_phy, phy->rx_phy);
    if (phy->tx_phy != want || phy->rx_phy != want) {
        request_phy(conn, split);
    } else if (!split) {
        /* PC-Verbindung steht auf 1M: jetzt das kurze Intervall nachfordern */
        k_work_reschedule(&host_params_work, K_MSEC(500));
    }
}

static void toucan_param_updated(struct bt_conn *conn, uint16_t interval, uint16_t latency,
                                 uint16_t timeout) {
    if (conn == host_conn && interval > HOST_INTERVAL) {
        /* Windows hat ein laengeres Intervall gesetzt: spaeter noch einmal fragen */
        k_work_reschedule(&host_params_work, K_SECONDS(2));
    }
}

BT_CONN_CB_DEFINE(toucan_phy_conn_cb) = {
    .connected = toucan_phy_connected,
    .disconnected = toucan_phy_disconnected,
    .le_phy_updated = toucan_phy_updated,
    .le_param_updated = toucan_param_updated,
};

/*
 * Standard-PHY 1M fuer vom PC angestossene Wechsel. Laeuft nach zmk_ble_init
 * (CONFIG_ZMK_BLE_INIT_PRIORITY = 50), das Bluetooth synchron startet.
 */
static int toucan_phy_default_1m(void) {
    if (!bt_is_ready()) {
        LOG_WRN("Bluetooth nicht bereit, Standard-PHY bleibt unveraendert");
        return 0;
    }

    struct net_buf *buf = bt_hci_cmd_create(BT_HCI_OP_LE_SET_DEFAULT_PHY,
                                            sizeof(struct bt_hci_cp_le_set_default_phy));
    if (buf == NULL) {
        LOG_WRN("Kein HCI-Puffer fuer Standard-PHY");
        return 0;
    }

    struct bt_hci_cp_le_set_default_phy *cp = net_buf_add(buf, sizeof(*cp));
    cp->all_phys = 0;
    cp->tx_phys = BT_HCI_LE_PHY_PREFER_1M;
    cp->rx_phys = BT_HCI_LE_PHY_PREFER_1M;

    int ret = bt_hci_cmd_send_sync(BT_HCI_OP_LE_SET_DEFAULT_PHY, buf, NULL);
    if (ret) {
        LOG_WRN("Standard-PHY 1M setzen fehlgeschlagen: %d", ret);
    }
    return 0;
}

SYS_INIT(toucan_phy_default_1m, APPLICATION, 60);
