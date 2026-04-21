#ifndef CONFIG_H
#define CONFIG_H

/* ============================================================
   CONFIG.H — Greenbox
   Parametri modificabili dall'utente:
   - Credenziali Blynk e WiFi
   - Range wellness per temperatura, suolo e luce
   (nel modificare i valore togliere le virgolette)
   ============================================================ */

/* ── BLYNK ──────────────────────────────────────────────────── */
#define BLYNK_TEMPLATE_ID   "your_template_id"
#define BLYNK_TEMPLATE_NAME "Greenbox"
#define BLYNK_AUTH_TOKEN    "your_auth_token"

/* ── WiFi ───────────────────────────────────────────────────── */
#define WIFI_SSID           "your_wifi_name"
#define WIFI_PASS           "your_wifi_password"

/* ── RANGE TEMPERATURA (°C) ─────────────────────────────────── */
#define TEMP_DEAD_LOW      "your_value"f
#define TEMP_OPT_LOW        "your_value"f
#define TEMP_OPT_HIGH       "your_value"f
#define TEMP_DEAD_HIGH        "your_value"f

/* ── RANGE UMIDITÀ SUOLO ────────────────────────────────────── */
// Valori raw ADC: secco e bagnato (da calibrare sul sensore)
#define SOIL_DRY_RAW        "your_value"
#define SOIL_WET_RAW         "your_value"
// Soglie wellness in percentuale
#define SOIL_DEAD_LOW_PCT     "your_value"
#define SOIL_OPT_LOW_PCT      "your_value"
#define SOIL_OPT_HIGH_PCT     "your_value"
#define SOIL_DEAD_HIGH_PCT    "your_value"

/* ── RANGE LUCE ─────────────────────────────────────────────── */
// Valori raw ADC: buio e luce massima (da calibrare sul sensore)
#define LIGHT_MIN_RAW          "your_value"
#define LIGHT_MAX_RAW       "your_value"
// Soglie wellness in percentuale
#define LIGHT_DEAD_LOW_PCT     "your_value"
#define LIGHT_OPT_LOW_PCT     "your_value"
#define LIGHT_OPT_HIGH_PCT    "your_value"
#define LIGHT_DEAD_HIGH_PCT   "your_value"

#endif // CONFIG_H