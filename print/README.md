# Print v2.0

1 print voor Lichtkrant Klein, Lichtkrant Groot en de Spreker. Je soldeert alleen wat jouw product nodig heeft. Alleen voor de **ESP32-C3 Super Mini**.

100 × 80 mm, 2 lagen. Schroefgaten (M3) 92 × 72 mm hart op hart, 4 mm van de rand.

![Voor- en achterkant](P2000-print-v2.0.png)

> **Geen 230V aansluiten.** Alles op deze print is voor hoogstens 30V en 5 A.

> **Nog niet gemaakt en getest.** Met de computer gecontroleerd: geen open verbindingen, geen kortsluitingen. Print eerst `P2000-print-v2.0-ware-grootte.pdf` op 100% en leg je onderdelen erop, vooral de ESP, buck-module en PCM5102. Bestel daarna het kleinste aantal en bouw er 1.

## Indeling

Elke functie heeft een eigen kader op de print, met alle onderdelen die erbij horen.

| Kader | Wat zit erin | Nodig voor |
| --- | --- | --- |
| `ESP32-C3 SUPER MINI` | de ESP, JP1 en D1 | alle drie |
| `LED 1`, `LED 2`, `LDR` | stekkers met hun weerstanden | alle drie |
| `IN/UIT 1`, `IN/UIT 2` | stekkers met hun weerstanden | alle drie |
| `SCHERM` | stekker voor het OLED | naar keuze |
| `I2C` | 2 stekkers voor uitbreiding | naar keuze |
| `RELAIS` | relais, aansturing, C2, de klem `LAMP/AMP` (`NC COM NO`) en de led `UITGANG AAN` met R18 | alle drie |
| `LICHTKRANT` | U1 en de stekker naar de leds. R8 en R9 zijn voor alle drie | Klein en Groot |
| `JP2 KIES VOEDING` | JP2, met een tekening van de 2 standen | alle drie |
| `5/12V IN` | klem van de voeding, D3, C1 en C5 | alle drie |
| `5V OK` | R19 en de stekker van de led die brandt als de print 5V heeft | alle drie |
| `LET OP` | korte waarschuwingen en zekeringen | - |
| `ALLEEN BIJ 12V` | buck-module, D4 en C4 | Spreker |
| `SPREKER` | geluid (PCM5102) | Spreker |

## Bestanden

| Bestand | Waarvoor |
| --- | --- |
| `P2000-print-v2.0-gerber.zip` | bestellen bij bijvoorbeeld JLCPCB |
| `P2000-print-v2.0.kicad_pcb` | ontwerp (KiCad), ook om te bestellen bij Aisler |
| `P2000-print-v2.0-ware-grootte.pdf` | op papier printen om te passen, vóór je bestelt |
| `P2000-print-v2.0-aansluiten-lichtkrant.pdf` | aansluitschema lichtkranten |
| `P2000-print-v2.0-aansluiten-spreker.pdf` | aansluitschema spreker |
| [`BESTELLIJST.md`](BESTELLIJST.md) | **onderdelen met links** |

## Bestellen

Upload `P2000-print-v2.0-gerber.zip`: 2 lagen, 100 × 80 mm, 1,6 mm dik, 1 oz koper, HASL loodvrij.

## Welke onderdelen

| Onderdelen | Klein en Groot | Spreker |
| --- | --- | --- |
| ESP32-C3 Super Mini op voetjes J12 en J13, JP1, D1 | ja | ja |
| R1 t/m R9, R14 t/m R17, Q1, Q2, D2, K1, C1, C2 | ja | ja |
| LED 1, LED 2, LDR, IN/UIT 1 en 2, SCHERM, I2C 1 en 2 | ja | ja |
| J4 (klem `LAMP/AMP`: `NC COM NO`) | lamp of zoemer | versterker |
| U1 met voetje, C3, R11, R12, R13, stekker `LICHTKRANT` | ja | niet nodig |
| JP2 (3 pinnen), D3, R19 en de led `5V OK` | ja | ja |
| C5 (elco 1000 µF) | **Groot: ja**, Klein: naar keuze | niet nodig |
| Klem `5/12V IN` | **5V** | **12V** |
| PCM5102 | nee | ja |
| Buck-module, C4, D4 | nee, alleen bij 12V | ja |
| R18 en de led `UITGANG AAN` | naar keuze | naar keuze |

## Super Mini

Zet hem met de USB naar de rand. Zo kijk je: chip naar je toe, USB naar boven.

| Links, van boven naar beneden | Rechts, van boven naar beneden |
| --- | --- |
| `5` `6` `7` `8` `9` `10` `20` `21` | `5V` `GND` `3V3` `4` `3` `2` `1` `0` |

**Vergelijk vóór het solderen alle cijfers op je bordje met die op de print.** Klopt de volgorde niet, gebruik dat bordje dan niet.

Sommige Super Mini's hebben een kleurenled op pin 8 of pin 10. Op pin 8 laat hij de status niet zien, op pin 10 (het relais) kan hij willekeurig oplichten. Dat is niet erg.

## Aansluitingen

| Plek op de print | Wat |
| --- | --- |
| `LICHTKRANT` | lichtkrant: GND, data, CS (bij Groot: strobe) en klok |
| `5/12V IN` | voeding van de print, draad van 0,75 mm² of dikker. Lichtkrant: 5 V na een zekering van 2 A. Spreker: 12 V na een zekering van 5 A traag |
| `LAMP/AMP`: `COM` en `NO` | schakelcontact van het relais, dicht bij een melding. Bij de Spreker zolang het licht is. Hoogstens 30V en 5 A. Lichtkrant: lamp of zoemer met eigen voeding en zekering. Spreker: 12 V naar de versterker |
| `LAMP/AMP`: `NC` | leeg laten |
| `IN/UIT 1`, `IN/UIT 2` | 5V, GND, pin 7 of pin 0, en 3,3V |
| `LED 1`, `LED 2`, `UITGANG AAN`, `5V OK` | MQTT, ntfy, relais aan en 5V aanwezig. Leds zonder extra weerstand, lange poot aan de + |
| `LDR` | lichtsensor, maakt niet uit hoe om |
| `SCHERM` | OLED, zie [Scherm](#scherm) |
| `I2C 1`, `I2C 2` | uitbreiding, zie [Iets extra's aansluiten](#iets-extras-aansluiten) |

| Jumper | Wat |
| --- | --- |
| `JP1` | geeft de ESP 5V van de print. **Eraf voordat je USB insteekt** |
| `JP2` | kiest de voeding: stand `5V` of stand `12V`, zie [JP1 en JP2](#jp1-en-jp2). **Staat er 12V op de ingang en JP2 op `5V`, dan gaat de ESP stuk** |

- Neem samen hoogstens 1 A uit de 5V-pinnen.
- Draai plus en min niet om. Gebeurt het toch, dan sluit D3 de voeding kort. De zekering brandt door of de voeding schakelt af. Bij de Spreker (voeding van 5 A, zekering 5 A traag) is het niet zeker dat de zekering doorbrandt en kan D3 heet worden. **Meet plus en min daarom voordat je aansluit.** Ging het toch mis, haal dan meteen de stekker eruit.
- Lichtkrant: sluit de dikke GND van de voeding aan vóór de stekker `LICHTKRANT`. Anders loopt de stroom van de leds door de dunne draad.

## IN/UIT 1 en 2

Standaard doen ze niets uit zichzelf. Sluit je er iets op aan, zet dan een regel in `config.h`, bijvoorbeeld `#define INUIT_1 3` voor een knop op `IN/UIT 1`. Upload daarna 1 keer via USB.

| Keuze | Wat |
| --- | --- |
| `0` | standaard: alleen met de opdracht `uit1` of `uit2`, of als de Pi het vraagt |
| `1` | uitgang, aan bij elke melding |
| `2` | uitgang, aan bij een melding met voorrang. Spreker: aan zolang hij spreekt |
| `3` | ingang voor een knop of sensor. De stand gaat naar MQTT |

| Gebruik | Aansluiten |
| --- | --- |
| **Uitgang** (`0`, `1` of `2`) | module met VCC op `5V`, GND op `GND` en het signaal op de pin (`7` of `0`). Kies een module die **hoog-actief** is en op 3,3V schakelt |
| **Ingang met knop** (`3`) | knop tussen de pin en `3V3` |
| **Ingang met sensor** (`3`) | sensor op `3V3` of `5V` en `GND`, het signaal op de pin. Het signaal mag maximaal **3,3V** zijn |

**Zet nooit 5V op de pin**, dan kan de ESP stukgaan. De pin kan geen lamp of relaisspoel rechtstreeks aansturen. Neem samen maximaal ongeveer 1 A uit de 5V-pinnen en 0,1 A uit de 3,3V-pinnen: die 3,3V komt van het ESP-bordje.

## Scherm

Een scherm van 0,96 inch (SSD1306, 4 pinnen, I²C) past direct op `SCHERM` en **valt helemaal binnen de print**. Hij is 27,3 × 27,8 mm. De 2 witte hoekjes onder het kader `LICHTKRANT` geven aan waar de onderkant komt. Het hangt boven lage onderdelen, los van de C3 en de andere modules.

> **Op je scherm moet van links naar rechts `GND VCC SCL SDA` staan.** Staat er iets anders, gebruik dan draden en verbind naam met naam. Anders zijn plus en min omgedraaid en gaat het scherm stuk.

1. Soldeer een female header van 4 pinnen op `SCHERM`.
2. U1 zit onder het scherm: gebruik een gewoon laag voetje.
3. Steek het scherm erop, met de pinnen boven. Het hangt dan boven het kader `LICHTKRANT`. Ondersteun de onderkant met een stukje schuim of dubbelzijdig tape, zodat het geen soldeerpunten raakt.

- Het gebruikt pin 5 en 6, dezelfde als `I2C 1` en `I2C 2`.
- **Een ander scherm, bijvoorbeeld 1,3 inch (SH1106):** past niet direct op de print. Verbind het met draden van hoogstens ongeveer 20 cm en zet `SCHERM` op `2` in `config.h`.
- **Met draden** kan een scherm ook op `I2C 1` of `I2C 2`. Gebruik hoogstens 1 scherm.
- Het [kastje](../kastje/README.md) heeft een venster voor het scherm van 0,96 inch.

## Iets extra's aansluiten

**Alle pinnen van de Super Mini zijn in gebruik.** Losse vrije pinnen zijn er dus niet. Dit kan wel:

- **`IN/UIT 1` en `IN/UIT 2`** voor een knop, sensor of module.
- **`I2C 1` en `I2C 2`** voor een I²C-sensor of een uitbreidingsbordje met extra in- en uitgangen, ook naast het scherm. De twee stekkers zijn gelijk.

| Pin van de I2C-stekker | 1 | 2 | 3 | 4 | 5 |
| --- | --- | --- | --- | --- | --- |
| Wat | GND | 3V3 | SCL (pin 5) | SDA (pin 6) | 5V |

- De eerste 4 staan in dezelfde volgorde als op de meeste modules: `GND VCC SCL SDA`. Vergelijk het altijd met jouw module.
- **`SCL` en `SDA` mogen hoogstens 3,3V zijn.** Voed een I²C-module daarom op `3V3`. De `5V` is alleen voor een module die zelf 3,3V op `SCL` en `SDA` zet.
- Elke module op I²C heeft een eigen adres nodig. Het scherm gebruikt `0x3C` of `0x3D`.
- Houd de draden kort, hoogstens ongeveer 20 cm.
- Met de opdracht `i2c` zie je of het bordje de module ziet.
- De software gebruikt nu alleen het scherm. Voor iets anders op I²C moet er code bij.

## Veiligheid

| Plek | Zekering | Waar |
| --- | --- | --- |
| `5/12V IN` met 5 V | **2 A** | in de rode draad, vlak bij de verdeelklem. Bij Klein mag ook de zekeringhouder in het kastje |
| `5/12V IN` met 12 V | **5 A traag** | in de rode draad, of de zekeringhouder in het kastje |
| Voeding van de lamp | passend bij de lamp, hoogstens 5 A | in de plus, vlak bij de voeding van de lamp |
| Converter van 12 of 24 V naar 5 V, 5 A | **3 A traag** | in de rode draad vóór de converter, vlak bij de voeding |
| Elke module van Klein | **2 A** | in de rode draad, vlak bij de verdeelklem |
| Elke ledprint van Groot | **3 A**, voorlopig | in de rode draad, vlak bij de verdeelklem. Meet eerst de stroom |

- **Altijd met zekering.** Zonder zekering kan een kortsluiting brand geven, en dan beschermt D3 ook niet.
- **Nooit 230V** op de print of in het kastje. Gebruik een kant-en-klare voeding met CE-keurmerk, buiten het kastje.
- Een open voeding zoals de Mean Well LRS heeft blote 230V-klemmen. Die moet in een eigen, dichte behuizing.
- Haal de spanning eraf voordat je iets aansluit of soldeert.
- Laat de eerste print een uur draaien terwijl je erbij blijft en voel of er iets heet wordt.
- **Nooit 24V op `5/12V IN`.** De buck-module kan hoogstens 20 V hebben.
- Een motor of spoel op `LAMP/AMP`? Zet daar een diode of snubber bij, anders branden de contacten in.

Nagerekend voor 1 oz koper: de sporen van het relais worden bij 5 A ongeveer 9 tot 12 °C warmer, de 5V-sporen bij 2 A ongeveer 10 °C. Sporen en afstanden zijn 0,2 mm of meer, dat is ruimer dan JLCPCB nodig heeft.

De wifi-antenne heeft onder zich een vrij stuk zonder koper. De ideale 15 mm rondom past niet op deze print. Leg er geen kabels of metaal overheen.

## Waarom deze onderdelen

- **U1 (74AHCT125)**: de ESP geeft 3,3V, de lichtkrant wil minstens 3,5V zien. U1 maakt er 5V van. De PCM5102 zit vóór U1, die wil juist 3,3V.
- **R11, R12, R13 (100 Ω)**: dempen storing op de draden naar de lichtkrant.
- **R8 (10k)**: laat de ESP goed opstarten (pin 2) en dooft bij Groot meestal de leds tijdens een reset. **R9 (10k)**: houdt de klok stil.
- **K1 met Q1, Q2 en R4 t/m R7**: schakelt de lamp of de versterker. Tijdens het opstarten blijft het relais uit.
- **R14, R15 (1k)**: begrenzen de stroom bij IN/UIT. **R16, R17 (10k)** houden de pin laag.
- **D1, JP1 en JP2**: houden USB, de ESP en de buck uit elkaar.
- **D3**: sluit de voeding kort als je plus en min omdraait. **D4**: houdt omgedraaide spanning weg bij de buck.
- **C1, C2, C3, C4, C5**: houden de spanning rustig. C1 zit er altijd op. C5 zit op de ingang, dus vóór JP2, en vangt bij Groot de stroompieken van de leds op, via de draad naar de verdeelklemmen. Houd die draad kort (hoogstens 20 cm) en 0,75 mm² of dikker.
- **Led `5V OK` met R19**: brandt als de voeding, de zekering en JP2 in orde zijn. Hij ziet niet of de spanning te hoog is: meten blijft nodig.

**De contacten `NC`, `COM` en `NO` zitten nergens anders aan vast.** Er komt dus geen spanning uit de klem: die sluit je zelf aan op `COM`. De led `UITGANG AAN` zit naast de spoel van het relais en gebruikt geen pin van de ESP.

## Solderen

Ga uit van de opdruk op de print en sla over wat jouw product niet nodig heeft. Werk van laag naar hoog:

1. Weerstanden: R1 R2 = 220, R4 = 4k7, R6 R14 R15 = 1k, R18 en R19 = 1k (staan rechtop, het lijf in de cirkel), R11 R12 R13 = 100, R3 R5 R7 R8 R9 R16 R17 = 10k.
2. Diodes: D1 (1N5819), D2 (1N4007), D3 (1N5408), D4 (1N5819). Streep aan de kant van de `K`.
3. IC-voet U1: **inkeping naar de USB-kant**. De chip pas als laatste erin.
4. C2 en C3 (100 nF): maakt niet uit hoe om.
5. Q1 (BC557) en Q2 (SS8050): platte kant zoals getekend.
6. Pinnen, voetjes voor de ESP, relais K1 en schroefklemmen (openingen naar de rand).
7. C1 en C5 (1000 µF, 25V) en C4 (100 µF): lange poot bij de `+`.
8. Spreker: PCM5102 met 6 pinnen, jack naar de rand. Buck-module met 4 pinnen links, van boven naar beneden `EN`, `IN+`, `GND`, `VO+`. **Vergelijk de namen op je module met die op de print**, andersom gaat hij stuk.
9. Meet met de ESP en U1 er nog uit. Tussen `5V` en `GND` van `I2C 1`, en tussen `5/12V IN` + en -, mag de multimeter niet blijven piepen.
10. Lichtkrant: **sluit de leds nog niet aan**. Zet JP2 op stand `5V`. Zet de 5V aan en meet tussen `GND` en de onderste pin van `JP1`: ongeveer 4,7 tot 5V. Zet de 5V weer uit. Doe dan pas U1 en de ESP erin, en sluit daarna de leds aan. Bij Groot kunnen de leds zonder werkende ESP blijven branden en stukgaan.
11. Spreker: stel nu eerst de buck af, zie [JP1 en JP2](#jp1-en-jp2). Doe dit **voordat** de ESP erin gaat.

### JP1 en JP2

| Jumper | Verbindt | Wanneer eraf |
| --- | --- | --- |
| **JP1** | 5V van de print naar de ESP | elke keer als je USB insteekt |
| **JP2** | de 5V voor de hele print, uit de ingang of uit de buck-module | alleen bij het afstellen van de buck |

JP2 heeft 3 pinnen en 1 jumper:

| Op `5/12V IN` | JP2 | Buck-module, D4 en C4 |
| --- | --- | --- |
| **5V** | stand `5V`, linker 2 pinnen | niet nodig |
| **12V** | stand `12V`, rechter 2 pinnen | nodig, eerst afstellen |

> **Meet eerst de spanning en zet dan pas JP2 erop.** 12V op de ingang met JP2 op `5V` maakt de ESP stuk. Daar zit geen beveiliging tegen.

**Lichtkrant Klein en Groot:** stand `5V`.

**Spreker:** de buck-module maakt van 12V een spanning die je zelf instelt. Staat die te hoog, dan gaan de ESP en de PCM5102 stuk. Stel hem daarom eerst af, met JP2 eraf:

1. Haal JP1 en JP2 eraf en de ESP eruit. Laat de versterker los.
2. Zet de 12V aan en meet tussen `VO+` en `GND`.
3. Draai aan het schroefje van de buck-module tot er **5,0V** staat.
4. Zet de 12V uit. Zet dan JP2 op stand `12V`, die blijft er voortaan op.
5. Zet de ESP erin en daarna JP1 erop.

Daarna verder met [de spreker aansluiten](../speaker/README.md#aansluiten).
