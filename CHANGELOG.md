# Changelog

## 1.1.0 - 29 december 2026

**1 repo voor alles.** Lichtkrant Klein, Lichtkrant Groot en de Spreker zitten nu in hetzelfde programma. `PRODUCT` in `config.h` kiest welke het is.

- Alleen nog voor de ESP32-C3 Super Mini. Het schermpje van 0,42 inch en het andere bordje zijn eruit.
- `SCHERM` heeft nieuwe keuzes: `0` geen, `1` 0,96 inch, `2` 1,3 inch. `SCHERM_EXTERN` is vervallen.
- Spreker: `DIN` van de PCM5102 zit op pin **2** (was 10), de versterker op pin **10** (was 2). Zo passen alle drie op dezelfde print.
- `config.h` is nu heel kort: alleen product en aantal modules of volume. De rest heeft een vaste waarde in `standaard.h`.
- `IN/UIT 1` en `IN/UIT 2` doen standaard niets. Gebruik je ze, zet dan `INUIT_1` of `INUIT_2` in `config.h`.
- Alle pinnen staan bij elkaar in `pinnen.h`.
- Helderheid gaat bij Klein nu ook van 1 tot en met 10, met de opdracht `helder 5`.
- Nieuwe opdracht `i2c`: laat zien wat er op `SCHERM`, `I2C 1` en `I2C 2` zit.
- Bijwerken: elk product heeft een eigen map op de branch `update`.

**Print v2.0:** 1 print voor alle drie, 100 × 80 mm.

- Helemaal opnieuw ingedeeld: elke functie heeft een eigen kader met alles wat erbij hoort.
- Alleen voetjes voor de Super Mini.
- `EXTRA PINNEN` is weg, want die pinnen waren al in gebruik. In de plaats: 2 I²C-stekkers met 3,3V, 5V en GND.
- De 12 V van de versterker gaat nu via het relais in plaats van via een MOSFET. Je hoort dus een klik.
- Beveiliging: D5 beschermt de 5V tegen omdraaien, samen met de zekering van 2 A. De zekeringen staan op de print.
- Meer vrije ruimte onder de wifi-antenne, bredere sporen en grotere teksten.
- Schroefgaten 92 × 72 mm uit elkaar (was 92 × 52 mm).

**Kastje:** 1 kastje voor alle drie, met venster voor het scherm en dopjes voor de gaten die je niet gebruikt.
