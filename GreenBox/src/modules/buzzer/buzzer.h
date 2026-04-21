#ifndef BUZZER_H
#define BUZZER_H

/* ============================================================
   BUZZER.H — Greenbox
   Gestione buzzer passivo: melodie, allarmi, volume.
   ============================================================ */

/* ── INIZIALIZZAZIONE ───────────────────────────────────────── */
// Configura il canale LEDC e collega il pin buzzer.
// Chiamare in setup().
void buzzerBegin();

/* ── RIPRODUZIONE NOTE ──────────────────────────────────────── */
// Suona una nota alla frequenza e durata indicate (ms).
// Il volume viene letto da g_potRaw o da volumeApp se > 0.
void playNote(int freq, int duration);

/* ── MELODIE ────────────────────────────────────────────────── */
// Melodia felice: suona quando viene rilevata un'annaffiatura.
void playMelody();

// Nota triste: suona ogni ALERT_INTERVAL_MS se un sensore
// è in zona critica e l'allarme è abilitato.
void playSadNote();

/* ── LOGICA PRINCIPALE ──────────────────────────────────────── */
// Restituisce true se almeno un sensore è in zona critica.
bool isCritical();

// Gestisce rilevamento annaffiatura e allarme sensori.
// Chiamare a ogni ciclo del loop().
void handleBuzzer();

#endif // BUZZER_H