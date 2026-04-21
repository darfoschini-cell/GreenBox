/* ============================================================
   GLOBALS.CPP — Greenbox
   Definizioni delle variabili globali condivise.
   ============================================================ */

#include "globals.h"

/* ── LETTURE SENSORI ────────────────────────────────────────── */
float g_temperature   = 0.0f;
float g_humidity      = 0.0f;
int   g_soilRaw       = 0;
int   g_lightRaw      = 0;

/* ── WELLNESS (0–255) ───────────────────────────────────────── */
int   g_wellnessTemp  = 0;
int   g_wellnessSoil  = 0;
int   g_wellnessLight = 0;

/* ── FRAME ICONE OLED (0–9) ─────────────────────────────────── */
int   g_frameTemp     = 0;
int   g_frameSoil     = 0;
int   g_frameLight    = 0;

/* ── BUZZER ─────────────────────────────────────────────────── */
int           g_lastSoilPct       = 0;
bool          g_alertEnabled      = true;
unsigned long g_lastAlertMs       = 0;

/* ── POTENZIOMETRO / VOLUME ─────────────────────────────────── */
int           g_potRaw            = 0;
int           g_potVolumePct      = 0;
int           g_potLastLockPct    = 0;
unsigned long g_potOverlayUntilMs = 0;

/* ── VOLUME DA APP BLYNK (V4, 0–255) ───────────────────────── */
int           volumeApp           = 0;