/*
 * Futura Backlight mit weichem Ein- und Ausblenden
 *
 * LED-Treiber zwischen ZMKs Backlight und dem PWM-Ausgang (Q1): ZMK meldet nur
 * die Zielhelligkeit (0-100 %), dieser Treiber faehrt schrittweise dorthin.
 *
 *   Einschalten / Aufwachen aus Deep Sleep : ZMK laedt den gespeicherten Zustand
 *                                            -> weich einblenden
 *   Inaktiv (CONFIG_ZMK_IDLE_TIMEOUT)      : weich ausblenden
 *   Tastendruck danach                     : weich einblenden
 *   Helligkeit aendern / Fn+B aus          : kurzer Uebergang
 *
 * Das Ausschalten bei Inaktivitaet ersetzt CONFIG_ZMK_BACKLIGHT_AUTO_OFF_IDLE.
 * ZMKs gespeicherter An/Aus-Zustand bleibt dabei unangetastet.
 */

#define DT_DRV_COMPAT futura_fade_backlight

#include <zephyr/device.h>
#include <zephyr/drivers/led.h>
#include <zephyr/drivers/pwm.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>

#include <zmk/activity.h>
#include <zmk/event_manager.h>
#include <zmk/events/activity_state_changed.h>

LOG_MODULE_REGISTER(futura_fade, CONFIG_ZMK_LOG_LEVEL);

BUILD_ASSERT(!IS_ENABLED(CONFIG_ZMK_BACKLIGHT_AUTO_OFF_IDLE),
             "Ausblenden bei Idle macht futura_fade: ZMK_BACKLIGHT_AUTO_OFF_IDLE=n setzen");

/* Ein Schritt pro PWM-Periode (20 ms) */
#define TICK_MS 20
/* Wahrgenommene Helligkeit 0..1000; Tastgrad = (level/1000)^2, weil das Auge
 * Unterschiede im Dunkeln viel staerker sieht als im Hellen. */
#define LEVEL_MAX 1000

static const struct pwm_dt_spec pwm = PWM_DT_SPEC_GET(DT_CHILD(DT_DRV_INST(0), led_0));

static uint8_t requested; /* von ZMK gewuenschte Helligkeit in Prozent */
static bool idle;

static uint16_t level;     /* aktuell */
static uint16_t from_level;
static uint16_t to_level;
static uint32_t elapsed_ms;
static uint32_t duration_ms;
static struct k_work_delayable fade_work;

/* Wurzel aus dem Tastgrad: percent -> level */
static uint16_t level_for_percent(uint8_t percent) {
    uint32_t square = (uint32_t)percent * (LEVEL_MAX * LEVEL_MAX / 100);
    uint32_t root = 0;

    while ((root + 1) * (root + 1) <= square) {
        root++;
    }
    return root;
}

static int apply_level(void) {
    uint32_t pulse =
        (uint32_t)((uint64_t)pwm.period * level * level / ((uint64_t)LEVEL_MAX * LEVEL_MAX));

    return pwm_set_pulse_dt(&pwm, pulse);
}

static void fade_step(struct k_work *work) {
    elapsed_ms += TICK_MS;

    if (elapsed_ms >= duration_ms) {
        level = to_level;
    } else {
        int32_t delta = (int32_t)to_level - (int32_t)from_level;

        level = from_level + delta * (int32_t)elapsed_ms / (int32_t)duration_ms;
    }

    int rc = apply_level();
    if (rc != 0) {
        LOG_ERR("PWM set failed: %d", rc);
        return;
    }

    if (level != to_level) {
        k_work_reschedule(&fade_work, K_MSEC(TICK_MS));
    }
}

static void fade_to(uint8_t percent, uint32_t ms) {
    uint16_t target = level_for_percent(percent);

    /* Gleiches Ziel: eine laufende Blende nicht neu starten */
    if (target == to_level) {
        return;
    }

    from_level = level;
    to_level = target;
    elapsed_ms = 0;
    duration_ms = ms;
    k_work_reschedule(&fade_work, K_MSEC(TICK_MS));
}

static int fade_set_brightness(const struct device *dev, uint32_t led, uint8_t value) {
    if (led != 0 || value > 100) {
        return -EINVAL;
    }

    bool was_dark = (requested == 0);

    requested = value;
    if (!idle) {
        fade_to(value, was_dark ? CONFIG_FUTURA_FADE_IN_MS : CONFIG_FUTURA_FADE_CHANGE_MS);
    }
    return 0;
}

static int fade_on(const struct device *dev, uint32_t led) {
    return fade_set_brightness(dev, led, 100);
}

static int fade_off(const struct device *dev, uint32_t led) {
    return fade_set_brightness(dev, led, 0);
}

static int fade_activity_listener(const zmk_event_t *eh) {
    const struct zmk_activity_state_changed *ev = as_zmk_activity_state_changed(eh);
    if (ev == NULL) {
        return ZMK_EV_EVENT_BUBBLE;
    }

    bool now_idle = (ev->state != ZMK_ACTIVITY_ACTIVE);

    if (now_idle != idle) {
        idle = now_idle;
        if (idle) {
            fade_to(0, CONFIG_FUTURA_FADE_OUT_MS);
        } else {
            fade_to(requested, CONFIG_FUTURA_FADE_IN_MS);
        }
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(futura_fade, fade_activity_listener);
ZMK_SUBSCRIPTION(futura_fade, zmk_activity_state_changed);

static int fade_init(const struct device *dev) {
    if (!pwm_is_ready_dt(&pwm)) {
        LOG_ERR("Backlight PWM not ready");
        return -ENODEV;
    }

    k_work_init_delayable(&fade_work, fade_step);
    return apply_level();
}

static const struct led_driver_api fade_api = {
    .on = fade_on,
    .off = fade_off,
    .set_brightness = fade_set_brightness,
};

/* Muss vor ZMKs backlight_init (APPLICATION) bereit sein */
DEVICE_DT_INST_DEFINE(0, fade_init, NULL, NULL, NULL, POST_KERNEL, CONFIG_LED_INIT_PRIORITY,
                      &fade_api);
