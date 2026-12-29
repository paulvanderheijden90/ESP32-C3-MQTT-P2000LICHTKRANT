// ============================================================
// klein.h - Lichtkrant Klein: alleen de aansturing van de MAX7219-modules (FC-16, 4-in-1)
// De meldingen, de klok, het OLED en het relais staan in lichtkrant.h.
// Bibliotheek alleen voor dit product: MD_MAX72XX
// ============================================================
#pragma once
#define PROJECT    "Lichtkrant Klein"
#define UPDATE_MAP "klein"

#include <MD_MAX72xx.h>
#include <SPI.h>
#include "algemeen.h"

#define KRANT_BLOK  8            // een blokje is 8 x 8
#define KRANT_RIJEN 8
#define KRANT_KLOK  4            // klok op de laatste 4 blokjes
#define KRANT_MAX   (32 * 8)

GETAL(modules,    MATRIX_MODULES,   4, 32)
const int naad = 0;              // geen ruimte tussen de blokjes

#include "lichtkrant.h"

MD_MAX72XX* mx = nullptr;        // pas in setup(): dan is het aantal modules bekend
int felheid = 2;                 // 0 tot en met 15, zoals de MAX7219 hem wil

int krantLetter(uint8_t c, uint8_t* k) { return mx->getChar(c, 8, k); }

void krantUit(const uint8_t* b) {
  mx->control(MD_MAX72XX::UPDATE, MD_MAX72XX::OFF);
  for (int x = 0; x < kolommen; x++) mx->setColumn(kolommen - 1 - x, b[x]);
  mx->control(MD_MAX72XX::UPDATE, MD_MAX72XX::ON);
}

// Alle registers elke 5 s opnieuw zetten: nodig als de 5V van de modules pas later aangaat of als
// een storing, zoals het schakelen van het relais, een module heeft verstoord.
void krantAan(bool aan) {
  static uint32_t vorige = 0;
  static int stond = -1;
  if (aan == stond && millis() - vorige < 5000) return;
  stond = aan;
  vorige = millis();
  mx->control(MD_MAX72XX::TEST, MD_MAX72XX::OFF);
  mx->control(MD_MAX72XX::DECODE, MD_MAX72XX::OFF);
  mx->control(MD_MAX72XX::SCANLIMIT, 7);
  mx->control(MD_MAX72XX::INTENSITY, felheid);
  mx->control(MD_MAX72XX::SHUTDOWN, aan ? MD_MAX72XX::OFF : MD_MAX72XX::ON);
}

void krantHelder(int stand) {      // 1 tot en met 10 omrekenen naar 0 tot en met 15
  felheid = ((stand - 1) * 15 + 4) / 9;
  mx->control(MD_MAX72XX::INTENSITY, felheid);
}

void productStart() {
  lichtkrantPinnen();
  algemeenMonitor();
  mx = new MD_MAX72XX(MD_MAX72XX::FC16_HW, PIN_DATA, PIN_KLOK, PIN_KIES, modules);
  if (!mx->begin()) logf("START", "FOUT: te weinig geheugen voor %d modules", modules);
  krantHelder(helder);
  krantAan(true);
  mx->clear();
  lichtkrantStart();
}

void productStap() { lichtkrantLoop(); }
