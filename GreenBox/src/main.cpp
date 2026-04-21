/* ============================================================
   MAIN.CPP — Greenbox
   ESP32 DevKit — Monitoraggio Peperomia caperata

   BLYNK virtual pins:
     V0 → temperatura (°C)
     V1 → umidità suolo (%)
     V2 → luce (%)
     V3 → umidità aria (%)
     V4 ← slider volume da app (0–255, sovrascrive potenziometro)

   COMANDI SERIALE:
     'a' → attiva/disattiva allarme sensori
   ============================================================ */

/* ── BLYNK — deve essere PRIMA di ogni altro include ────────── */
#include "config.h"
#include <BlynkSimpleEsp32.h>
#include <WiFi.h>

/* ── MODULI PROGETTO ────────────────────────────────────────── */
#include "hardware.h"
#include "modules/globals/globals.h"
#include "modules/sensors/sensors.h"
#include "modules/display/display.h"
#include "modules/buzzer/buzzer.h"

/* ── BLYNK TIMER ────────────────────────────────────────────── */
BlynkTimer blynkTimer;

/* ══════════════════════════════════════════════════════════════
   BLYNK — invio dati e ricezione comandi
   ══════════════════════════════════════════════════════════════ */
void sendData() {
  int soilPercent  = constrain(
    (int)map(g_soilRaw,  SOIL_DRY_RAW,  SOIL_WET_RAW,  0, 100), 0, 100);
  int lightPercent = constrain(
    (int)map(g_lightRaw, LIGHT_MIN_RAW, LIGHT_MAX_RAW, 0, 100), 0, 100);

  Blynk.virtualWrite(V0, g_temperature);
  Blynk.virtualWrite(V1, soilPercent);
  Blynk.virtualWrite(V2, lightPercent);
  Blynk.virtualWrite(V3, (int)g_humidity);
}

// Slider V4 nell'app → aggiorna volumeApp (0–255)
BLYNK_WRITE(V4) {
  volumeApp = constrain(param.asInt(), 0, 255);
}

/* ══════════════════════════════════════════════════════════════
   SERIALE — 'a' per attivare/disattivare allarme sensori
   ══════════════════════════════════════════════════════════════ */
void handleSerial() {
  if (!Serial.available()) return;
  char cmd = Serial.read();
  if (cmd == 'a' || cmd == 'A') {
    g_alertEnabled = !g_alertEnabled;
    Serial.printf("Allarme: %s\n", g_alertEnabled ? "ATTIVO" : "DISATTIVATO");
  }
}

/* ══════════════════════════════════════════════════════════════
   PULSANTE
   ══════════════════════════════════════════════════════════════ */
void handleButton() {
  // da implementare
}

/* ══════════════════════════════════════════════════════════════
   DEBUG
   ══════════════════════════════════════════════════════════════ */
void printDebug() {
  Serial.println(F("====== GREENBOX DEBUG ======"));
  Serial.printf("Temp    : %.1f C   | wellness: %3d | frame: %d\n",
                g_temperature, g_wellnessTemp, g_frameTemp);
  Serial.printf("Suolo   : %4d raw  | wellness: %3d | frame: %d\n",
                g_soilRaw, g_wellnessSoil, g_frameSoil);
  Serial.printf("Luce    : %4d raw  | wellness: %3d | frame: %d\n",
                g_lightRaw, g_wellnessLight, g_frameLight);
  Serial.printf("Umid.aria: %.1f %%\n", g_humidity);
  Serial.printf("Pot/vol.: %4d raw  | duty: %3d  | %%vol: %d\n",
                g_potRaw,
                (int)map(g_potRaw, 0, 4095, 0, 127),
                g_potVolumePct);
  Serial.printf("Allarme : %s\n",
                g_alertEnabled ? "ATTIVO" : "DISATTIVATO");
  Serial.println(F("============================"));
}

/* ══════════════════════════════════════════════════════════════
   SETUP
   ══════════════════════════════════════════════════════════════ */
void setup() {
  Serial.begin(115200);

  buzzerBegin();
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  sensorsBegin();

  if (!displayBegin()) {
    Serial.println(F("OLED non trovato!"));
    for (;;);
  }

  playIntroAnimation();

  // Legge subito il potenziometro per inizializzare il volume
  g_potRaw         = constrain(analogRead(PIN_POT), 0, 4095);
  g_potVolumePct   = (int)map(g_potRaw, 0, 4095, 0, 100);
  g_potLastLockPct = g_potVolumePct;

  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASS);
  blynkTimer.setInterval(2000L, sendData);

  Serial.println(F("GREENBOX pronto. 'a' per attivare/disattivare l'allarme."));
}

/* ══════════════════════════════════════════════════════════════
   LOOP
   ══════════════════════════════════════════════════════════════ */
void loop() {
  Blynk.run();
  blynkTimer.run();
  handleSerial();
  readSensors();
  updatePotVolumeOverlay();
  calcWellness();
  updateDisplay();
  printDebug();
  handleBuzzer();
  handleButton();
  delay(1000);
}