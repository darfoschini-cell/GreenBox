#ifndef SENSORS_H
#define SENSORS_H

/* ============================================================
   SENSORS.H — Greenbox
   Lettura sensori e calcolo wellness.
   ============================================================ */

/* ── LETTURA SENSORI ────────────────────────────────────────── */
// Legge DHT11, suolo, luce e potenziometro;
// aggiorna le variabili globali corrispondenti.
void readSensors();

// Aggiorna g_potOverlayUntilMs se il potenziometro
// supera la deadzone rispetto all'ultimo valore registrato.
void updatePotVolumeOverlay();

/* ── CALCOLO WELLNESS ───────────────────────────────────────── */
// Calcola g_wellnessTemp/Soil/Light e i relativi frame icona.
void calcWellness();

// Funzioni di calcolo per singolo sensore (0–255).
int calcTempWellness(float temp);
int calcSoilWellness(int raw);
int calcLightWellness(int raw);

/* ── INIZIALIZZAZIONE ───────────────────────────────────────── */
// Inizializza i pin e i sensori (DHT11, suolo, luce, potenziometro).
// Chiamare in setup().
void sensorsBegin();

#endif // SENSORS_H