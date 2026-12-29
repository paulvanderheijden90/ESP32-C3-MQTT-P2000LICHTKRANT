/*
  P2000 op een ESP32-C3 Super Mini: Lichtkrant Klein, Lichtkrant Groot of Spreker

  1 programma voor alle drie. Kies het product bovenaan in config.h:
    #define PRODUCT KLEIN      lichtkrant met MAX7219-modules
    #define PRODUCT GROOT      lichtkrant met grote ledprints (TS-A20666)
    #define PRODUCT SPREKER    leest meldingen voor

  Krijgt de meldingen van de Raspberry Pi (Rpi-P2000-home) via MQTT en ntfy tegelijk; de eerste
  telt. Haalt bij elke start en als de wifi terugkomt zelf een nieuwe versie op van GitHub.

  config.h      jouw keuzes, zo kort mogelijk
  standaard.h   de overige instellingen, hoef je niet aan te passen
  geheim.h      wifi en logins, maak je zelf van geheim.example.h
  pinnen.h      welke pin waarvoor, hoort bij print v2.0
  algemeen.h    wifi, MQTT, ntfy, logboek, lichtsensor, leds, OLED en opdrachten
  bijwerken.h   nieuwe versie ophalen
  lichtkrant.h  Klein en Groot: meldingen, wachtrij, klok, helderheid en relais
  klein.h       alleen Klein: MAX7219-modules
  groot.h       alleen Groot: ledprints, met ledprint.h
  spreker.h     alleen Spreker: geluid en versterker

  Bibliotheken: WebSockets (Links2004), ArduinoJson 7, U8g2, PubSubClient, MD_MAX72XX (voor Klein)
  Uitleg: README.md en de map docs
*/

#define VERSIE      "1.1.0"       // hoger maken = alle bordjes halen hem op
#define UPDATE_REPO "ESP32-C3-MQTT-P2000LICHTKRANT"

#define KLEIN   1
#define GROOT   2
#define SPREKER 3
#include "config.h"
#include "standaard.h"

#if PRODUCT == KLEIN
#include "klein.h"
#elif PRODUCT == GROOT
#include "groot.h"
#elif PRODUCT == SPREKER
#include "spreker.h"
#else
#error "Kies in config.h bij PRODUCT: KLEIN, GROOT of SPREKER"
#endif

void setup() { productStart(); }
void loop()  { productStap(); }
