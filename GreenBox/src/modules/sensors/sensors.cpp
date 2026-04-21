/* ============================================================
   SENSORS.CPP — Greenbox
   Implementazione lettura sensori e calcolo wellness.
   ============================================================ */

#include "sensors.h"
#include "../../config.h"
#include "../../hardware.h"
#include "../globals/globals.h"

#include <DHT.h>
#include <Arduino.h>

static DHT dht(PIN_DHT, DHT_TYPE);

/* ── INIZIALIZZAZIONE ───────────────────────────────────────── */
// Chiamare in setup() prima di usare readSensors()
void sensorsBegin() {
  dht.begin();
}

/* ── LETTURA SENSORI ────────────────────────────────────────── */
void readSensors() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t)) g_temperature = t;
  if (!isnan(h)) g_humidity    = h;

  g_soilRaw  = analogRead(PIN_SOIL);
  g_lightRaw = analogRead(PIN_PHOTO);

  g_potRaw       = constrain(analogRead(PIN_POT), 0, 4095);
  g_potVolumePct = (int)map(g_potRaw, 0, 4095, 0, 100);
}

void updatePotVolumeOverlay() {
  if (abs(g_potVolumePct - g_potLastLockPct) >= POT_DEADZONE_PCT) {
    g_potLastLockPct    = g_potVolumePct;
    g_potOverlayUntilMs = millis() + POT_OVERLAY_MS;
  }
}

/* ── WELLNESS ───────────────────────────────────────────────── */
int calcTempWellness(float temp) {
  if (temp <= TEMP_DEAD_LOW  || temp >= TEMP_DEAD_HIGH) return 0;
  if (temp >= TEMP_OPT_LOW   && temp <= TEMP_OPT_HIGH)  return 255;
  if (temp < TEMP_OPT_LOW)
    return (int)((temp - TEMP_DEAD_LOW) /
                 (TEMP_OPT_LOW - TEMP_DEAD_LOW) * 255.0f);
  else
    return (int)((TEMP_DEAD_HIGH - temp) /
                 (TEMP_DEAD_HIGH - TEMP_OPT_HIGH) * 255.0f);
}

int calcSoilWellness(int raw) {
  int pct = (int)map(raw, SOIL_DRY_RAW, SOIL_WET_RAW, 0, 100);
  pct = constrain(pct, 0, 100);
  if (pct <= SOIL_DEAD_LOW_PCT  || pct >= SOIL_DEAD_HIGH_PCT) return 0;
  if (pct >= SOIL_OPT_LOW_PCT   && pct <= SOIL_OPT_HIGH_PCT)  return 255;
  if (pct < SOIL_OPT_LOW_PCT)
    return (int)((float)(pct - SOIL_DEAD_LOW_PCT) /
                 (SOIL_OPT_LOW_PCT - SOIL_DEAD_LOW_PCT) * 255.0f);
  else
    return (int)((float)(SOIL_DEAD_HIGH_PCT - pct) /
                 (SOIL_DEAD_HIGH_PCT - SOIL_OPT_HIGH_PCT) * 255.0f);
}

int calcLightWellness(int raw) {
  int pct = (int)map(raw, LIGHT_MIN_RAW, LIGHT_MAX_RAW, 0, 100);
  pct = constrain(pct, 0, 100);
  if (pct <= LIGHT_DEAD_LOW_PCT  || pct >= LIGHT_DEAD_HIGH_PCT) return 0;
  if (pct >= LIGHT_OPT_LOW_PCT   && pct <= LIGHT_OPT_HIGH_PCT)  return 255;
  if (pct < LIGHT_OPT_LOW_PCT)
    return (int)((float)(pct - LIGHT_DEAD_LOW_PCT) /
                 (LIGHT_OPT_LOW_PCT - LIGHT_DEAD_LOW_PCT) * 255.0f);
  else
    return (int)((float)(LIGHT_DEAD_HIGH_PCT - pct) /
                 (LIGHT_DEAD_HIGH_PCT - LIGHT_OPT_HIGH_PCT) * 255.0f);
}

void calcWellness() {
  g_wellnessTemp  = constrain(calcTempWellness(g_temperature), 0, 255);
  g_wellnessSoil  = constrain(calcSoilWellness(g_soilRaw),     0, 255);
  g_wellnessLight = constrain(calcLightWellness(g_lightRaw),   0, 255);

  g_frameTemp  = map(g_wellnessTemp,  0, 255, 0, 9);
  g_frameSoil  = map(g_wellnessSoil,  0, 255, 0, 9);
  g_frameLight = map(g_wellnessLight, 0, 255, 0, 9);
}