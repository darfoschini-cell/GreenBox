/* ============================================================
   BUZZER.CPP — Greenbox
   Implementazione gestione buzzer passivo.
   ============================================================ */

#include "buzzer.h"
#include "../../hardware.h"
#include "../globals/globals.h"
#include "notes.h"
#include "../../config.h"
#include <Arduino.h>

/* ── INIZIALIZZAZIONE ───────────────────────────────────────── */
void buzzerBegin() {
  ledcSetup(LEDC_CH_BUZZER, LEDC_FREQ, LEDC_RES);
  ledcAttachPin(PIN_BUZZER, LEDC_CH_BUZZER);
}

/* ── RIPRODUZIONE NOTE ──────────────────────────────────────── */
void playNote(int freq, int duration) {
  uint32_t duty;
  if (volumeApp > 0) {
    duty = (uint32_t)map(volumeApp, 0, 255, 0, 127);
  } else {
    duty = (uint32_t)map(g_potRaw, 0, 4095, 0, 127);
  }

  if (duty == 0) {
    delay(duration);
    return;
  }

  ledcWriteTone(LEDC_CH_BUZZER, (double)freq);
  ledcWrite(LEDC_CH_BUZZER, duty);
  delay(duration);
  ledcWriteTone(LEDC_CH_BUZZER, 0);
}

/* ── MELODIE ────────────────────────────────────────────────── */
void playMelody() {
  playNote(NOTE_E6, 125); delay(5);
  playNote(NOTE_G6, 125); delay(5);
  playNote(NOTE_E7, 125); delay(5);
  playNote(NOTE_C7, 125); delay(5);
  playNote(NOTE_D7, 125); delay(5);
  playNote(NOTE_G7, 125);
}

void playSadNote() {
  playNote(NOTE_C3, 400);
  delay(100);
  playNote(NOTE_B2, 600);
}

/* ── LOGICA PRINCIPALE ──────────────────────────────────────── */
bool isCritical() {
  return (g_wellnessTemp == 0 ||
          g_wellnessSoil == 0 ||
          g_wellnessLight == 0);
}

void handleBuzzer() {
  // ── 1. Rilevamento annaffiatura ──────────────────────────────
  int currentPct = (int)map(g_soilRaw, SOIL_DRY_RAW, SOIL_WET_RAW, 0, 100);
  currentPct = constrain(currentPct, 0, 100);
  if (currentPct - g_lastSoilPct >= WATERING_THRESHOLD_PCT) {
    playMelody();
  }
  g_lastSoilPct = currentPct;

  // ── 2. Allarme sensori critici ───────────────────────────────
  if (g_alertEnabled && isCritical()) {
    unsigned long now = millis();
    if (now - g_lastAlertMs >= ALERT_INTERVAL_MS) {
      playSadNote();
      g_lastAlertMs = now;
    }
  }
}