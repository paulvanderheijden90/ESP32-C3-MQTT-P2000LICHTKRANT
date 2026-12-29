# Kastje voor print v2.0

1 kastje voor Lichtkrant Klein, Lichtkrant Groot en de Spreker. Er zitten gaten in voor alle drie. Wat je niet gebruikt maak je dicht met een dopje.

![Kastje open](img/open.png)

> **Nog niet geprint en gepast.** In het model raakt niets elkaar (behalve C5 en een zekeringhouder, gebruik er 1 van de 2), maar de hoogtes van de losse onderdelen zijn geschat. Leg eerst de print met onderdelen klaar en meet de punten onder [Eerst meten](#eerst-meten).

## Printen

| Bestand | Wat | Maat |
| --- | --- | --- |
| **`stl/kastje-alles-in-1.stl`** | alles op 1 bed | 188 × 237 mm |
| `stl/los/bak.stl` | bak | 153,8 × 115,8 × 40,6 mm |
| `stl/los/deksel.stl` | deksel | 126,8 × 115,8 × 6 mm |
| `stl/los/dopjes.stl` | 15 dopjes | - |

PETG, 0,2 mm, 4 wanden, 20 % vulling, zonder support. Alles ligt al goed op het bed. Dicht is het kastje 43,6 mm hoog.

![Op het printbed](img/printbed.png)

## Welk gat is waarvoor

| Plek | Lichtkrant Klein en Groot | Spreker |
| --- | --- | --- |
| USB-kant: vierkant gat | USB | USB |
| USB-kant: 4 sleuven, vanaf de USB geteld | `I2C`, leds en LDR, `IN/UIT 1`, `IN/UIT 2` | `I2C`, dopje, `IN/UIT 1`, `IN/UIT 2` |
| Links: sleuf | kabel naar de lichtkrant | dopje |
| Andere kant: gat van 11,5 mm | dopje | audiokabel |
| Andere kant: gat van 12,2 mm | 5V-kabel van de verdeelklemmen | DC-chassisdeel |
| Andere kant: gat van 12,6 mm | Klein: zekeringhouder (2 A) of dopje. **Groot: dopje**, want C5 zit in de weg. De zekering komt dan bij de verdeelklemmen | zekeringhouder (5 A traag) |
| Andere kant: gat van 8,5 mm | dopje | 12V-kabel naar de versterker |
| Rechts: gat van 7 mm | kabel van de lamp of zoemer | dopje |
| Deksel: `1`, `2` en `LDR` | dopjes: leds en LDR zitten in de voorkant of de lijst | leds van 3 mm en LDR |
| Deksel: `AMP` | led `UITGANG AAN`, of dopje | led `UITGANG AAN`, of dopje |
| Deksel: venster | scherm van 0,96 inch, of het plaatje | scherm van 0,96 inch, of het plaatje |

De led `5V OK` heeft geen eigen gat. Je ziet hem met het deksel open, of gebruik het gat `AMP`.

**Spreker:** de 2 lasklemmen van de 12 V staan niet in het model. Kijk eerst of ze naast de zekeringhouder passen, en leg ze anders buiten het kastje.

Zit de lichtkrant niet in een voorkant met leds en LDR, gebruik dan de gaten in het deksel.

## In elkaar zetten

1. Knip de pootjes onder de print kort (hoogstens 4 mm).
2. Hang de bak op door de 4 ogen (gaten 4,5 mm). De gaten zitten 139,8 × 50 mm uit elkaar.
3. Zet het DC-chassisdeel en de zekeringhouder vast, of steek de voedingskabel erdoor. Leg een tie-wrap om de kabel en het boogje in de bodem.
4. Sluit de draden aan op de schroefklemmen **voordat** je de print vastzet.
5. Schroef de print vast met 4 schroeven M3 × 8. USB naar het vierkante gat.
6. Voer de kabels met stekkertjes door de sleuven.
7. Lijm leds en LDR in het deksel en sluit ze aan. Houd de draadjes zo lang dat het deksel open kan.
8. Druk de dopjes van buiten in de gaten die over zijn.
9. Deksel erop met 4 verzonken schroeven M3 × 10.

![Dicht](img/dicht.png)

De openingen in de zijkant en het deksel laten warmte weg. Voel de eerste keer na een uur of het kastje niet heet wordt. Alleen voor binnen, op een droge plek. **Geen 230V in dit kastje.**

## Eerst meten

| Meet | Nu in het model | Verander in `kastje.scad` |
| --- | --- | --- |
| Midden van de audiostekker boven de print | 6,6 mm (module direct gesoldeerd) | `audio_z`, op voetjes 12.6 |
| Hoogste onderdeel boven de print | 31 mm vrij | `boven` |
| Gat voor het DC-chassisdeel | 12,2 mm | `voed_gat` |
| Schroefdraad van de zekeringhouder | 12,6 mm | `zek_gat` |
| Plek van het beeld van je scherm | midden 24,7 mm van links en 48,1 mm van de USB-kant van de print | `raam_p` |
| Dopje te strak of te los | 0,15 mm per kant | `klem` |

Kies met `deel` wat je wilt zien of opslaan. Met `deel = "controle"` zie je of er iets botst: het beeld moet leeg zijn.
