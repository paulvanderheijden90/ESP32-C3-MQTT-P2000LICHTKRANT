# P2000-ETL: lichtkranten en speaker

**ETL** = *Extract, Transform, Load*: P2000-meldingen ophalen, omzetten en afleveren. De Raspberry Pi haalt ze op en zet ze om, deze bordjes laten ze zien of lezen ze voor.

| Kies | Voor |
| --- | --- |
| **[Optie lichtkrant](lichtkrant/README.md)** | Lichtkrant Klein en Lichtkrant Groot |
| **[Optie speaker](speaker/README.md)** | de Spreker |

Drie P2000-melders met **1 programma, 1 print en 1 kastje**. Ze krijgen de meldingen van [Rpi-P2000-home](https://github.com/paulvanderheijden90/Rpi-P2000-home) (privé) via MQTT en ntfy.

| Product | Wat | `PRODUCT` in `config.h` |
| --- | --- | --- |
| **Lichtkrant Klein** | tekst over MAX7219-modules | `KLEIN` |
| **Lichtkrant Groot** | tekst over grote ledprints TS-A20666 | `GROOT` |
| **Spreker** | leest de melding voor over 4 speakers | `SPREKER` |

**Versie 1.1.0** · print v2.0 · alleen voor de **ESP32-C3 Super Mini**

![Print v2.0](print/P2000-print-v2.0.png)

> **Stand van zaken:** alle drie de programma's compileren, de print is met de computer gecontroleerd en het kastje past in het model. De nieuwe print, het kastje en versie 1.1.0 zijn **nog niet op echte hardware getest**. Begin met 1 exemplaar.

## Waar staat wat

| Map | Inhoud |
| --- | --- |
| [`lichtkrant/`](lichtkrant/README.md) | alleen lichtkrant: uitleg, [voorkant van Groot](lichtkrant/voorkant-groot/README.md) en [lijst van Klein](lichtkrant/lijst-klein/README.md) |
| [`speaker/`](speaker/README.md) | alleen speaker: uitleg en het [spraakprogramma](speaker/pi) voor de Raspberry Pi |
| [`p2000/`](p2000) | het programma voor de ESP32, voor alle drie |
| [`print/`](print/README.md) | print v2.0: bestellen, solderen en aansluiten, met [bestellijst](print/BESTELLIJST.md) |
| [`kastje/`](kastje/README.md) | 3D-geprint kastje, voor alle drie |
| [`docs/`](docs) | uitleg die voor alle drie geldt |

| Uitleg | Voor |
| --- | --- |
| [Lichtkrant Klein en Groot](lichtkrant/README.md) | aansluiten, instellen en opdrachten |
| [Spreker](speaker/README.md) | aansluiten, het spraakprogramma, instellen en opdrachten |
| [Verbinding](docs/verbinding.md) | wifi, MQTT, ntfy, leds, bijwerken en storingen |
| [Berichten](docs/berichten.md) | voorbeelden van alles wat je kunt sturen |
| Uitleg op 1 A4 om op te hangen | [Klein](lichtkrant/handleiding-kazerne-klein.pdf) en [Groot](lichtkrant/handleiding-kazerne-groot.pdf) |
| [Wijzigingen](CHANGELOG.md) | per versie |

### 3D-printen

In `kastje/`, `lichtkrant/voorkant-groot/` en `lichtkrant/lijst-klein/` staat een STL met alles op 1 printbed (256 × 256 mm). In `los/` staat elk deel apart. Lichtkrant Groot met 20 schermen is te groot voor 1 bed, die is verdeeld over 4.

Alles is getekend in [OpenSCAD](https://openscad.org): open het `.scad`-bestand als je een maat wilt veranderen.

> Van Lichtkrant Groot zijn de clips geprint en gepast (31 december 2026). De koppelstukjes tussen de delen zijn nieuw en nog niet getest. De rest is ook nog niet geprint. Print eerst het proefstuk of 1 deel.

## Van niets naar een werkend bordje

1. **Bestel de onderdelen**: [bestellijst](print/BESTELLIJST.md). Leg ze op de [tekening op ware grootte](print/P2000-print-v2.0-ware-grootte.pdf), geprint op 100%. Past alles? **Bestel dan pas de print**, het kleinste aantal.
2. **Soldeer** alleen wat jouw product nodig heeft: [print](print/README.md#welke-onderdelen).
3. **Zet het programma erop** via USB, zie hieronder.
4. **Sluit aan**: [lichtkrant](lichtkrant/README.md#aansluiten) of [spreker](speaker/README.md#aansluiten).
5. **Test** met een opdracht aan dat ene bordje, bijvoorbeeld `uitruk Dit is een test` (lichtkrant) of `riedeltje` (Spreker).
6. **Print het kastje** en bouw alles in: [kastje](kastje/README.md).

## Programma erop zetten

Alleen de eerste keer, of als je een instelling verandert.

1. Installeer in de Arduino IDE **esp32** van Espressif, versie 3.3 of hoger. Kies het bord *ESP32C3 Dev Module*.
2. Zet **USB CDC On Boot** op *Enabled* en **Partition Scheme** op *Huge APP (3MB No OTA/1MB SPIFFS)*. Updates via wifi blijven gewoon werken: de map heeft een eigen indeling (`partitions.csv`).
3. Installeer deze bibliotheken: **WebSockets** (Markus Sattler), **ArduinoJson** (7), **U8g2**, **PubSubClient** (Nick O'Leary) en **MD_MAX72XX** (majicDesigns).
4. Download deze repo (*Code* → *Download ZIP*), pak hem uit en open `p2000/p2000.ino`. De andere bestanden in die map openen vanzelf mee.
5. Kies bovenaan in **`config.h`** het product:

   ```cpp
   #define PRODUCT  KLEIN        // <<< KLEIN, GROOT of SPREKER
   ```

   Vul daarna alleen het deel van jouw product in: `MATRIX_MODULES` (Klein en Groot), `MATRIX_OMGEKEERD` (Groot: `1` in de 3D-geprinte voorkant) of `VOLUME` (Spreker). Meer hoeft niet.
6. Kopieer `geheim.example.h` naar **`geheim.h`** en vul de regels met `<<<` in: wifi, logins, ntfy-kanaal en een eigen naam bij `APPARAAT`.
7. **Haal eerst de voeding los en jumper JP1 eraf.** Steek dan pas de USB-kabel in.
8. Klik op *Upload*. Lukt dat niet: houd **BOOT** vast, druk op **RESET**, laat **BOOT** los en probeer opnieuw.
9. Haal USB los, zet JP1 terug en zet de voeding aan. LED 1, LED 2 en `5V OK` horen alle drie te branden.

> **Controleer `PRODUCT` voordat je uploadt.** Met het verkeerde programma werkt hij niet. Bij Lichtkrant Groot kunnen leds dan blijven branden en stukgaan: haal er in dat geval meteen de 5V af.

## Van een oude repo overstappen

Deze repo vervangt `ESP32-C3-MQTT-Lichtkrant-Klein`, `ESP32-C3-MQTT-Lichtkrant-Groot` en `ESP32-C3-MQTT-Spreker`.

- Een bordje met oude software kijkt nog in zijn oude repo. Zet versie 1.1.0 er daarom **1 keer via USB** op. Daarna gaat bijwerken weer vanzelf.
- Je oude `geheim.h` kun je zo in de map `p2000` zetten, er is niets aan veranderd.
- **Lichtkrant met print v1.0 en een Super Mini:** werkt ook met dit programma, de pinnen zijn gelijk.
- **ESP32-C3 met 0,42 inch schermpje:** het schermpje blijft zwart, dat zit niet meer in het programma. Gebruik een Super Mini met een extern scherm.
- **Spreker op print v1.0 of een breadboard:** werkt **niet** zonder aanpassen. `DIN` van de PCM5102 ging van pin 10 naar **2**, de versterker van pin 2 naar **10**.

## Nieuwe versie uitbrengen

1. Verander de code en probeer hem via USB op 1 bordje.
2. Maak `VERSIE` in `p2000/p2000.ino` hoger, bijvoorbeeld van `1.1.0` naar `1.1.1`. Zet het in `CHANGELOG.md`.
3. Zet het op `main`. GitHub bouwt alle drie de producten (tabblad *Actions*).
4. Herstart de bordjes, of stuur de opdracht `update`.

Alle drie hebben hetzelfde versienummer. Een wijziging voor 1 product laat dus ook de andere bijwerken.

> Een extra naast de pieper, geen vervanging. Zonder stroom of internet komt er niets binnen.
