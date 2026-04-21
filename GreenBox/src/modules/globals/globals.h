#ifndef GLOBALS_H
#define GLOBALS_H

/* ============================================================
   GLOBALS.H — Greenbox
   Dichiarazioni extern delle variabili globali condivise.
   Le definizioni vere e proprie sono in globals.cpp.
   ============================================================ */

#include <Arduino.h>

/* ── LETTURE SENSORI ────────────────────────────────────────── */
extern float g_temperature;
extern float g_humidity;
extern int   g_soilRaw;
extern int   g_lightRaw;

/* ── WELLNESS (0–255) ───────────────────────────────────────── */
extern int   g_wellnessTemp;
extern int   g_wellnessSoil;
extern int   g_wellnessLight;

/* ── FRAME ICONE OLED (0–9) ─────────────────────────────────── */
extern int   g_frameTemp;
extern int   g_frameSoil;
extern int   g_frameLight;

/* ── BUZZER ─────────────────────────────────────────────────── */
extern int           g_lastSoilPct;
extern bool          g_alertEnabled;
extern unsigned long g_lastAlertMs;

/* ── POTENZIOMETRO / VOLUME ─────────────────────────────────── */
extern int           g_potRaw;
extern int           g_potVolumePct;
extern int           g_potLastLockPct;
extern unsigned long g_potOverlayUntilMs;

/* ── VOLUME DA APP BLYNK (V4, 0–255) ───────────────────────── */
extern int           volumeApp;

#endif // GLOBALS_H