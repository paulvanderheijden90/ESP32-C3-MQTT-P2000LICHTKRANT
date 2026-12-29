// ============================================================
// pinnen.h - alle pinnen van de ESP32-C3 Super Mini op print v2.0
// Verander je hier iets, dan klopt het niet meer met de print.
// ============================================================
#pragma once

const int PIN_IN_UIT[2]  = { 7, 0 };   // IN/UIT 1 en 2, aan = 3,3V
const int PIN_LED1       = 1;          // MQTT
const int PIN_LED2       = 20;         // ntfy
const int PIN_LED_INTERN = 8;          // blauwe led op het bordje, laag = aan
const int PIN_LDR        = 3;          // lichtsensor
const int PIN_SCL        = 5;          // SCHERM, I2C 1 en I2C 2
const int PIN_SDA        = 6;
const int PIN_RELAIS     = 10;         // laag = aan. Lichtkrant: lamp of zoemer. Spreker: 12V van de versterker

// Dezelfde 3 pinnen, per product iets anders:
//                                  Klein   Groot    Spreker (PCM5102)
const int PIN_KLOK       = 4;      // CLK     klok     BCK
const int PIN_DATA       = 21;     // DIN     data     LCK
const int PIN_KIES       = 2;      // CS      strobe   DIN

// Pin 9 is de BOOT-knop en wordt niet gebruikt.
