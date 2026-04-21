#ifndef DISPLAY_H
#define DISPLAY_H

/* ============================================================
   DISPLAY.H — Greenbox
   Gestione display OLED SSD1306 e animazione iniziale.
   ============================================================ */

#include <Arduino.h>

/* ── INIZIALIZZAZIONE ───────────────────────────────────────── */
// Inizializza il display; chiamare in setup().
// Restituisce false se il display non viene trovato.
bool displayBegin();

/* ── ANIMAZIONE INIZIALE ────────────────────────────────────── */
void playIntroAnimation();

/* ── SCHERMATA PRINCIPALE ───────────────────────────────────── */
// Disegna le icone wellness (sole, goccia, termometro)
// oppure l'overlay del volume se attivo.
void updateDisplay();

/* ── UTILITY ────────────────────────────────────────────────── */
void drawCenteredLine(const char* s, int y, uint8_t textSize);
void drawVolumeAlarmScreen(int volumePct);

#endif // DISPLAY_H