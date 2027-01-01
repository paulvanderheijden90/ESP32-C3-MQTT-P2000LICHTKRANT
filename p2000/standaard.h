// ============================================================
// standaard.h - de vaste waarden. Hier hoef je niets aan te passen.
// Wil je toch iets anders, zet die regel dan in config.h. Die gaat voor.
// ============================================================
#pragma once

// ---------- IN/UIT 1 en 2 ----------
// 0 = doet niets uit zichzelf, alleen met de opdracht uit1 / uit2 of als de Pi het vraagt
// 1 = uitgang, aan bij elke melding
// 2 = uitgang, aan bij een melding met voorrang. Spreker: aan zolang hij spreekt
// 3 = ingang voor een knop (tussen de pin en 3V3) of sensor. NOOIT 5V op de pin
#ifndef INUIT_1
#define INUIT_1          0     // pin 7
#endif
#ifndef INUIT_2
#define INUIT_2          0     // pin 0
#endif

// ---------- Voor alle drie ----------
#ifndef UITGANG_SECONDEN
#define UITGANG_SECONDEN 15    // zo lang gaan IN/UIT 1 en 2 aan
#endif
#ifndef SCHERM
#define SCHERM           1     // 1 = 0,96 inch (SSD1306), 2 = 1,3 inch (SH1106), 0 = geen. Zit er geen op, dan merkt hij dat zelf
#endif
#ifndef LICHTSENSOR
#define LICHTSENSOR      1     // 0 = altijd aan, ook in het donker
#endif
#ifndef LDR_LICHT
#define LDR_LICHT        1000  // daarboven is het licht (0 tot en met 4095). Meten: opdracht "ldr"
#endif
#ifndef LDR_DONKER
#define LDR_DONKER       700   // daaronder is het donker
#endif
#ifndef DONKER_SEC
#define DONKER_SEC       30    // zo lang donker voordat hij uitgaat
#endif
#ifndef UPDATE_AAN
#define UPDATE_AAN       1     // 0 = niet zelf bijwerken
#endif
#ifndef NTFY_AAN
#define NTFY_AAN         1     // 0 = alleen MQTT
#endif
#ifndef MQTT_LOG
#define MQTT_LOG         1     // 0 = logboek alleen via USB
#endif

// ---------- Lichtkrant Klein en Groot ----------
#if PRODUCT != SPREKER
#ifndef MATRIX_HELDER
#define MATRIX_HELDER    (PRODUCT == KLEIN ? 2 : 7)    // 1 (zwak) tot en met 10 (fel). Makkelijker: opdracht "helder 5"
#endif
#ifndef MATRIX_SCROLL_MS
#define MATRIX_SCROLL_MS (PRODUCT == KLEIN ? 40 : 50)  // ms per kolom, lager = sneller
#endif
#ifndef MATRIX_OMGEKEERD
#define MATRIX_OMGEKEERD 0     // 1 = beeld op zijn kop
#endif
#ifndef MATRIX_KLOK
#define MATRIX_KLOK      1     // 0 = geen klok als er geen melding is
#endif
#ifndef MELDING_HERHALEN
#define MELDING_HERHALEN 1     // 0 = melding 1 keer voorbij
#endif
#ifndef MELDING_MINUTEN
#define MELDING_MINUTEN  1     // zo lang loopt een melding rond, 0 = blijven lopen
#endif
#ifndef MAX_OUD_SEC
#define MAX_OUD_SEC      300   // melding die later binnenkomt overslaan
#endif
#ifndef MATRIX_INDELING
#define MATRIX_INDELING  0     // alleen Groot. Tekst onleesbaar? Probeer 2, 8 en 10
#endif
#ifndef MATRIX_NAAD
#define MATRIX_NAAD      0     // alleen Groot. 1 = ruimte tussen de schermen telt mee
#endif

// ---------- Spreker ----------
#else
#ifndef TOON_AAN
#define TOON_AAN            2     // vooraf: 0 = geen toon, 1 = kazerne-alarm, 2 = riedeltje
#endif
#ifndef HERHALEN
#define HERHALEN            2     // zo vaak wordt een melding voorgelezen
#endif
#ifndef VERSTERKER
#define VERSTERKER          1     // 1 = 12V alleen aan bij een melding, 2 = aan zolang het licht is, 0 = altijd aan
#endif
#ifndef VERSTERKER_START_MS
#define VERSTERKER_START_MS 1500  // opstarttijd van de versterker. Mis je het begin: hoger
#endif
#ifndef VERSTERKER_NA_SEC
#define VERSTERKER_NA_SEC   5     // zo lang blijft hij aan na het spreken
#endif
#ifndef MAX_OUD_SEC
#define MAX_OUD_SEC         120   // melding die later binnenkomt overslaan
#endif
#endif
