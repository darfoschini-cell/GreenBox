/* ============================================================
   DISPLAY.CPP — Greenbox
   Implementazione gestione display OLED SSD1306.
   ============================================================ */

#include "display.h"
#include "../../hardware.h"
#include "../globals/globals.h"

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "bitmaps.h"   // da include/ — solo in questo file!

static Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

/* ── INIZIALIZZAZIONE ───────────────────────────────────────── */
bool displayBegin() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDR)) {
    return false;
  }
  display.clearDisplay();
  display.display();
  return true;
}

/* ── ANIMAZIONE INIZIALE ────────────────────────────────────── */
void playIntroAnimation() {
  for (int i = 0; i < epd_bitmap_allArray_LEN; i++) {
    display.clearDisplay();
    display.drawBitmap(0, 0, epd_bitmap_allArray[i],
                       SCREEN_WIDTH, SCREEN_HEIGHT, WHITE);
    display.display();
    delay(i == epd_bitmap_allArray_LEN - 1
          ? INTRO_LAST_FRAME_MS
          : INTRO_FRAME_DELAY_MS);
  }
}

/* ── UTILITY ────────────────────────────────────────────────── */
void drawCenteredLine(const char* s, int y, uint8_t textSize) {
  display.setTextSize(textSize);
  display.setTextColor(WHITE);
  int16_t  x1, y1;
  uint16_t w, h;
  display.getTextBounds(s, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((SCREEN_WIDTH - (int)w) / 2 - x1, y);
  display.print(s);
}

void drawVolumeAlarmScreen(int volumePct) {
  drawCenteredLine("VOLUME",  4, 1);
  drawCenteredLine("ALLARME", 16, 1);
  char buf[8];
  snprintf(buf, sizeof(buf), "%d%%", constrain(volumePct, 0, 100));
  drawCenteredLine(buf, 38, 2);
}

/* ── SCHERMATA PRINCIPALE ───────────────────────────────────── */
void updateDisplay() {
  display.clearDisplay();

  if (millis() < g_potOverlayUntilMs) {
    drawVolumeAlarmScreen(g_potVolumePct);
  } else {
    display.drawBitmap( 0, 12, sole_icons[g_frameLight],      39, 40, WHITE);
    display.drawBitmap(45, 12, goccia_icons[g_frameSoil],     39, 40, WHITE);
    display.drawBitmap(89, 12, termometro_icons[g_frameTemp], 39, 40, WHITE);
  }

  display.display();
}