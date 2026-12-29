/*
 * Futura Status LEDs
 *
 * LED_BT  : solide an  = aktives Profil verbunden
 *           blinkend    = Profil leer/ungebonded -> Pairing/Advertising
 *           aus         = Profil gebonded, Peer aktuell nicht verbunden
 * LED_BAT : solide an  = wird gerade geladen (unabhängig vom Akkustand)
 *           blinkend    = Akkustand <= CONFIG_FUTURA_STATUS_BATTERY_LOW_THRESHOLD und NICHT geladen
 *           aus         = sonst
 *
 * WICHTIG: zmk_ble_active_profile_is_connected()/is_open() werden hier so verwendet,
 * wie sie in den ZMK BLE-Status-Widgets (z.B. nice_view) genutzt werden. Bitte beim
 * ersten Build gegen zmk/app/include/zmk/ble.h prüfen, falls sich die Signaturen in
 * einer neueren ZMK-Version geändert haben sollten.
 */

#include <zephyr/init.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/led.h>
#include <zephyr/logging/log.h>

#include <zmk/event_manager.h>
#include <zmk/events/activity_state_changed.h>
#include <zmk/events/ble_active_profile_changed.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/activity.h>
#include <zmk/ble.h>
#include <zmk/battery.h>

LOG_MODULE_REGISTER(futura_status, CONFIG_ZMK_LOG_LEVEL);

static const struct led_dt_spec bt_led = LED_DT_SPEC_GET(DT_NODELABEL(bt_led));
static const struct led_dt_spec bat_led = LED_DT_SPEC_GET(DT_NODELABEL(bat_led));
/* Helligkeit in Prozent, im Overlay bei indicator_leds/caps_lock eingestellt */
#define STATUS_LED_PERCENT DT_PROP(DT_CHILD(DT_NODELABEL(indicator_leds), caps_lock), active_brightness)
static const struct gpio_dt_spec chg_status = GPIO_DT_SPEC_GET(DT_NODELABEL(chg_status), gpios);
static struct gpio_callback chg_status_cb;

/* ---------------------------- BT-Status-LED ---------------------------- */

static struct k_work_delayable bt_blink_work;
static bool bt_blinking;
static bool bt_led_on;

/* Deep-Sleep (sys_poweroff) schneidet die Stromversorgung der LEDs nicht ab -
 * die GPIOs behalten sonst einfach ihren letzten Zustand. Deshalb muessen
 * beide Status-LEDs bei ZMK_ACTIVITY_SLEEP explizit ausgeschaltet werden. */
static bool leds_suppressed;

static void bt_led_set(bool on) {
    bt_led_on = on;
    led_set_brightness_dt(&bt_led, on ? STATUS_LED_PERCENT : 0);
}

static void bt_blink_handler(struct k_work *work) {
    if (!bt_blinking) {
        return;
    }
    bt_led_set(!bt_led_on);
    k_work_reschedule(&bt_blink_work, K_MSEC(CONFIG_FUTURA_STATUS_BLINK_MS));
}

static void bt_update_state(void) {
    if (leds_suppressed) {
        bt_blinking = false;
        k_work_cancel_delayable(&bt_blink_work);
        bt_led_set(false);
        return;
    }

    bool connected = zmk_ble_active_profile_is_connected();
    bool open = zmk_ble_active_profile_is_open();

    if (connected) {
        bt_blinking = false;
        k_work_cancel_delayable(&bt_blink_work);
        bt_led_set(true);
    } else if (open) {
        if (!bt_blinking) {
            bt_blinking = true;
            k_work_reschedule(&bt_blink_work, K_MSEC(CONFIG_FUTURA_STATUS_BLINK_MS));
        }
    } else {
        bt_blinking = false;
        k_work_cancel_delayable(&bt_blink_work);
        bt_led_set(false);
    }
}

static int futura_ble_listener(const zmk_event_t *eh) {
    bt_update_state();
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(futura_ble_status, futura_ble_listener);
ZMK_SUBSCRIPTION(futura_ble_status, zmk_ble_active_profile_changed);

/* -------------------------- Battery-Low-LED ---------------------------- */

static struct k_work_delayable bat_blink_work;
static bool bat_blinking;
static bool bat_led_on;
static uint8_t bat_last_percent;

static bool chg_is_charging(void) { return gpio_pin_get_dt(&chg_status) > 0; }

static void bat_led_set(bool on) {
    bat_led_on = on;
    led_set_brightness_dt(&bat_led, on ? STATUS_LED_PERCENT : 0);
}

static void bat_blink_handler(struct k_work *work) {
    if (!bat_blinking) {
        return;
    }
    bat_led_set(!bat_led_on);
    k_work_reschedule(&bat_blink_work, K_MSEC(CONFIG_FUTURA_STATUS_BLINK_MS));
}

static void bat_update_state(uint8_t percent) {
    bat_last_percent = percent;

    if (leds_suppressed) {
        bat_blinking = false;
        k_work_cancel_delayable(&bat_blink_work);
        bat_led_set(false);
        return;
    }

    bool charging = chg_is_charging();
    bool low = percent > 0 && percent <= CONFIG_FUTURA_STATUS_BATTERY_LOW_THRESHOLD;

    if (charging) {
        bat_blinking = false;
        k_work_cancel_delayable(&bat_blink_work);
        bat_led_set(true);
    } else if (low) {
        if (!bat_blinking) {
            bat_blinking = true;
            k_work_reschedule(&bat_blink_work, K_MSEC(CONFIG_FUTURA_STATUS_BLINK_MS));
        }
    } else {
        bat_blinking = false;
        k_work_cancel_delayable(&bat_blink_work);
        bat_led_set(false);
    }
}

static int futura_battery_listener(const zmk_event_t *eh) {
    const struct zmk_battery_state_changed *ev = as_zmk_battery_state_changed(eh);
    if (ev == NULL) {
        return ZMK_EV_EVENT_BUBBLE;
    }
    bat_update_state(ev->state_of_charge);
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(futura_battery_status, futura_battery_listener);
ZMK_SUBSCRIPTION(futura_battery_status, zmk_battery_state_changed);

/* ------------------------- Activity/Sleep-State -------------------------- */

static int futura_activity_listener(const zmk_event_t *eh) {
    const struct zmk_activity_state_changed *ev = as_zmk_activity_state_changed(eh);
    if (ev == NULL) {
        return ZMK_EV_EVENT_BUBBLE;
    }

    leds_suppressed = (ev->state == ZMK_ACTIVITY_SLEEP);

    bt_update_state();
    bat_update_state(bat_last_percent);

    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(futura_activity_status, futura_activity_listener);
ZMK_SUBSCRIPTION(futura_activity_status, zmk_activity_state_changed);

static void chg_status_work_handler(struct k_work *work) { bat_update_state(bat_last_percent); }

K_WORK_DEFINE(chg_status_work, chg_status_work_handler);

static void chg_status_changed(const struct device *dev, struct gpio_callback *cb,
                                uint32_t pins) {
    k_work_submit(&chg_status_work);
}

/* --------------------------------- Init --------------------------------- */

static int futura_status_init(void) {
    if (!led_is_ready_dt(&bt_led) || !led_is_ready_dt(&bat_led) ||
        !gpio_is_ready_dt(&chg_status)) {
        LOG_ERR("Futura status LEDs/CHG GPIO not ready");
        return -ENODEV;
    }

    gpio_pin_configure_dt(&chg_status, GPIO_INPUT);
    gpio_pin_interrupt_configure_dt(&chg_status, GPIO_INT_EDGE_BOTH);
    gpio_init_callback(&chg_status_cb, chg_status_changed, BIT(chg_status.pin));
    gpio_add_callback(chg_status.port, &chg_status_cb);

    k_work_init_delayable(&bt_blink_work, bt_blink_handler);
    k_work_init_delayable(&bat_blink_work, bat_blink_handler);

    bt_update_state();
    bat_update_state(zmk_battery_state_of_charge());

    return 0;
}

SYS_INIT(futura_status_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);
