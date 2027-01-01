# Changelog

## Nog zonder nieuw nummer

- Spreker: met `VERSTERKER` op `2` staat de versterker aan zolang het licht is. 1 keer uploaden via USB.

## 1.1.0 - 1 januari 2027

Eerste versie van P2000-ETL.

**Programma:** 1 programma voor Lichtkrant Klein, Lichtkrant Groot en de Spreker. `PRODUCT` in `config.h` kiest welke het is.

- Alleen voor de ESP32-C3 Super Mini.
- Ontvangt meldingen via MQTT en ntfy tegelijk. De eerste telt.
- Haalt bij elke start en als de wifi terugkomt zelf een nieuwe versie op van GitHub.
- `config.h` is kort: alleen het product en het aantal modules of het volume. De rest heeft een vaste waarde in `standaard.h`.

**Print v2.0:** 1 print voor alle drie, 100 × 80 mm.

**Kastje:** 1 kastje voor alle drie, met een venster voor het scherm en dopjes voor de gaten die je niet gebruikt.

**3D-printen:** een voorkant voor Lichtkrant Groot en een lijst voor Lichtkrant Klein.
