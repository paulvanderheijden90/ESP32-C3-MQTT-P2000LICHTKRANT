// Instellingen zonder geheimen. Wifi en logins staan in geheim.h.
//
// Het bordje bewaart ze zodra je via USB uploadt. Een update van GitHub verandert ze niet:
// wijzig je hier iets, upload dan 1 keer via USB.
#pragma once

// ============================================================
// 1. WELK PRODUCT IS DIT BORDJE?
// ============================================================

#ifndef PRODUCT               // GitHub bouwt ze alle drie en kiest het product zelf
#define PRODUCT  KLEIN        // <<< KLEIN, GROOT of SPREKER
#endif

// ============================================================
// 2. ALGEMEEN - voor alle drie, zie docs/verbinding.md
// ============================================================

#define UPDATE_AAN    1      // 1 = bij het starten en als de wifi terugkomt een nieuwe versie ophalen
#define MQTT_LOG      1      // 1 = logboek ook via MQTT (esp/status/<APPARAAT>), 0 = alleen USB
#define NTFY_AAN      1      // 1 = ook via ntfy ontvangen, 0 = alleen MQTT
#define SCHERM        1      // OLED op SCHERM: 0 = geen, 1 = 0,96 inch (SSD1306), 2 = 1,3 inch (SH1106). Zit er geen, dan merkt hij dat zelf

// ---------- Lichtsensor ----------
#define LICHTSENSOR   1      // 1 = in het donker uit, 0 = altijd aan
#define LDR_LICHT     1000   // daarboven is het licht (0..4095). Meten: opdracht "ldr"
#define LDR_DONKER    700    // daaronder is het donker (lager dan LDR_LICHT)
#define DONKER_SEC    30     // zo lang donker voordat hij uitgaat

// ---------- IN/UIT 1 en 2 (pin 7 en pin 0) ----------
// Uitgang: 0 = alleen met de opdracht uit1 / uit2, 1 = bij elke melding,
//          2 = lichtkrant: alleen bij een melding met voorrang. Spreker: zolang hij spreekt
//          Voor een relais- of MOSFET-module die "hoog-actief" is en 3,3V begrijpt.
// Ingang:  3 = knop (tussen de pin en 3V3) of sensor met 3,3V-signaal. NOOIT 5V op de pin.
//          De stand gaat naar MQTT: esp/status/<APPARAAT>/in1 en /in2, "aan" of "uit".
#define INUIT_1          1
#define INUIT_2          2
#define UITGANG_SECONDEN 15  // zo lang gaan de uitgangen aan

// ============================================================
// 3. ALLEEN LICHTKRANT KLEIN - zie docs/lichtkrant.md
// ============================================================
#if PRODUCT == KLEIN

// Aantal blokjes van 8x8 leds. Een strip van 4-in-1 telt als 4,
// dus 1 strip = 4, 2 strips = 8, 3 strips = 12. Controleren: opdracht "matrix".
#define MATRIX_MODULES   12
#define MATRIX_HELDER    2   // helderheid 0 (zwak) tot en met 15 (fel). Feller = meer stroom
#define MATRIX_OMGEKEERD 0   // 1 = lichtkrant hangt op zijn kop: beeld 180 graden draaien
#define MATRIX_SCROLL_MS 40  // snelheid: ms per kolom, lager = sneller (25 = vlot, 40 = rustig)

// ============================================================
// 4. ALLEEN LICHTKRANT GROOT - zie docs/lichtkrant.md
// ============================================================
#elif PRODUCT == GROOT

// Aantal blokken van 5x7 leds. Een ledprint (TS-A20666) telt als 5,
// dus 1 print = 5, 2 prints = 10, 4 prints = 20. Controleren: opdracht "matrix".
#define MATRIX_MODULES   20
#define MATRIX_HELDER    7   // helderheid 1 (zwak) tot en met 10 (fel). Feller = meer stroom. Ook met de opdracht "helder 5"
#define MATRIX_OMGEKEERD 0   // 1 = lichtkrant hangt op zijn kop: beeld 180 graden draaien. In de 3D-geprinte voorkant: 1
#define MATRIX_SCROLL_MS 50  // snelheid: ms per kolom, lager = sneller (35 = vlot, 60 = rustig)
#define MATRIX_INDELING  0   // 0, 2, 8 of 10: het nummer dat de testsketch liet zien. Tekst onleesbaar? Probeer de andere
#define MATRIX_NAAD      0   // 1 = ruimte tussen de blokken telt mee als lege kolom, 0 = niet

// ============================================================
// 5. ALLEEN SPREKER - zie docs/spreker.md
// ============================================================
#elif PRODUCT == SPREKER

#define MAX_OUD_SEC         120   // melding die later dan dit binnenkomt overslaan, in seconden
#define VOLUME              40    // 0 tot en met 100. Begin laag! Ook met de opdracht "volume 40"
#define TOON_AAN            2     // vooraf: 0 = geen toon, 1 = kazerne-alarm, 2 = riedeltje (bij het regionale proefalarm altijd 4 piepjes)
#define HERHALEN            2     // zo vaak wordt een melding voorgelezen
#define VERSTERKER          1     // 1 = 12V alleen aan bij een melding, 0 = altijd aan
#define VERSTERKER_START_MS 1500  // zo lang heeft hij nodig om op te starten. Mis je het begin: hoger
#define VERSTERKER_NA_SEC   5     // zo lang blijft hij aan na het spreken

#endif

// ============================================================
// 6. BEIDE LICHTKRANTEN
// ============================================================
#if PRODUCT != SPREKER

#define MAX_OUD_SEC      300 // melding die later dan dit binnenkomt overslaan, in seconden
#define MATRIX_KLOK      1   // 1 = klok rechts als er geen melding loopt, 0 = geen klok
#define MELDING_HERHALEN 1   // 1 = melding blijft rondlopen, 0 = 1 keer voorbij
#define MELDING_MINUTEN  1   // zo lang loopt een melding rond, daarna weer de klok. 0 = blijven lopen

#endif
