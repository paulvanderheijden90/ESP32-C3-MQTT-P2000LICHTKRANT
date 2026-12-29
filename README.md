# ESP32-C3 MQTT P2000: lichtkranten en spreker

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
| [`p2000/`](p2000) | het programma voor de ESP32 |
| [`print/`](print/README.md) | print v2.0: bestellen, solderen en aansluiten, met [bestellijst](print/BESTELLIJST.md) |
| [`3d/`](3d/README.md) | alles om te 3D-printen: kastje, voorkant van Groot en lijst van Klein |
| [`pi/`](pi) | spraakprogramma op de Raspberry Pi, alleen voor de Spreker |
| [`docs/`](docs) | uitleg, zie hieronder |

| Uitleg | Voor |
| --- | --- |
| [Lichtkrant Klein en Groot](docs/lichtkrant.md) | aansluiten, instellen en opdrachten |
| [Spreker](docs/spreker.md) | aansluiten, het spraakprogramma, instellen en opdrachten |
| [Verbinding](docs/verbinding.md) | wifi, MQTT, ntfy, leds, bijwerken en storingen |
| [Berichten](docs/berichten.md) | voorbeelden van alles wat je kunt sturen |
| Uitleg op 1 A4 om op te hangen | [Klein](docs/handleiding-kazerne-klein.pdf) en [Groot](docs/handleiding-kazerne-groot.pdf) |
| [Wijzigingen](CHANGELOG.md) | per versie |

## Van niets naar een werkend bordje

1. **Bestel de onderdelen**: [bestellijst](print/BESTELLIJST.md). Leg ze op de [tekening op ware grootte](print/P2000-print-v2.0-ware-grootte.pdf), geprint op 100%. Past alles? **Bestel dan pas de print**, het kleinste aantal.
2. **Soldeer** alleen wat jouw product nodig heeft: [print](print/README.md#welke-onderdelen).
3. **Zet het programma erop** via USB, zie hieronder.
4. **Sluit aan**: [lichtkrant](docs/lichtkrant.md#aansluiten) of [spreker](docs/spreker.md#aansluiten).
5. **Test** met een opdracht aan dat ene bordje, bijvoorbeeld `uitruk Dit is een test` (lichtkrant) of `riedeltje` (Spreker).
6. **Print het kastje** en bouw alles in: [3d/kastje](3d/kastje/README.md).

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
