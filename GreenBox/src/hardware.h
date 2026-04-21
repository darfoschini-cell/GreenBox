#ifndef HARDWARE_H
#define HARDWARE_H

/* ============================================================
   HARDWARE.H — Greenbox
   Costanti legate all'hardware fisico.
   Modificare solo in caso di cambio circuito rispetto a quello mostrato nel video.
   ============================================================ */

/* ── PIN MAP (ESP32 DevKit) ─────────────────────────────────── */
#define PIN_PHOTO        35   // Fotoresistore       (analogico, input-only)
#define PIN_SOIL         34   // Soil Moisture Cap.  (analogico, input-only)
#define PIN_BUTTON       32   // Pushbutton          (digitale, INPUT_PULLUP)
#define PIN_POT          33   // Potenziometro vol.  (analogico)
#define PIN_BUZZER       27   // Buzzer passivo      (PWM/tone)
#define PIN_DHT          14   // DHT11
// OLED: SDA → D21, SCL → D22 (Wire di default su ESP32)

/* ── DHT ────────────────────────────────────────────────────── */
#define DHT_TYPE         DHT11

/* ── LEDC — canale PWM per il buzzer ────────────────────────── */
#define LEDC_FREQ        5000
#define LEDC_RES         8
#define LEDC_CH_BUZZER   0

/* ── OLED ───────────────────────────────────────────────────── */
#define SCREEN_WIDTH          128
#define SCREEN_HEIGHT          64
#define OLED_I2C_ADDR        0x3C
#define INTRO_FRAME_DELAY_MS  100
#define INTRO_LAST_FRAME_MS  1000

/* ── BUZZER ─────────────────────────────────────────────────── */
// Soglia minima di salita % umidità per rilevare un'annaffiatura
#define WATERING_THRESHOLD_PCT   15
// Intervallo tra note di allarme (ms)
#define ALERT_INTERVAL_MS     10000
// Deadzone potenziometro volume (% minima di variazione)
#define POT_DEADZONE_PCT          5
// Durata overlay volume su OLED (ms)
#define POT_OVERLAY_MS         2000

#endif // HARDWARE_H