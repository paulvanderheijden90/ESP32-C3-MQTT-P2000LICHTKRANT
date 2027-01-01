# Lichtkrant Klein en Groot

Alles wat alleen bij de lichtkranten hoort. Wifi, MQTT, ntfy en leds staan in [verbinding.md](../docs/verbinding.md), voorbeelden van alle berichten in [berichten.md](../docs/berichten.md).

## Wat doet hij

| Bericht | Lichtkrant | OLED | Leds | Relais, en `IN/UIT` als je die aanzet |
| --- | --- | --- | --- | --- |
| melding | tekst loopt rond | tekst, 1 minuut | 10 s flitsen | aan |
| regionaal proefalarm | tekst loopt rond | tekst, 1 minuut | 10 s flitsen | **uit** |
| debug van de Pi | niets | tekst, 1 minuut | 10 s flitsen | uit |
| landelijke testoproep | niets | alleen de tijd | 3 trage flitsen | uit |

- Elke melding loopt minstens 1 keer helemaal voorbij, nieuwe wachten op hun beurt (hoogstens 20, en niet langer dan 10 minuten).
- Een uitruk van Steenbergen (`brwstb` of `homealarm`) gaat voor en blijft minstens een minuut staan.
- In het donker blijft alleen de laatste melding bewaard, of een uitruk van de laatste 10 minuten.
- Zonder melding staat rechts de klok, op de laatste 4 blokjes (Klein) of 5 blokken (Groot).
- **Donker** (30 seconden): lichtkrant, relais en uitgangen blijven uit, **ook bij een uitruk**, tenzij de Pi `nacht` meestuurt. OLED en leds werken door.

**OLED in rust:** achter MQTT en ntfy staat `OK`, `WEG` of `UIT`, met de tijd van het laatste bericht. Bovenaan staat `Pi gestopt` of `Pi offline` als de ontvanger thuis niet werkt, en `LDR` in een gevuld vakje als het donker is. Rechtsboven staat de versie. Kijkt hij naar een update, dan staat er even `update?`. Bij een bericht zie je of het via MQTT, ntfy of allebei kwam.

De Pi bepaalt dit per soort melding, met het lijstje `DOEN` in `config.py` op de Pi:

| Woord | Wat de lichtkrant doet |
| --- | --- |
| `krant` | tekst over de lichtkrant |
| `oled` | tekst op het schermpje |
| `voorrang` | gaat voor andere meldingen en blijft langer staan |
| `relais-15` | relais 15 seconden aan, 1 tot en met 600 |
| `uit1-30`, `uit2-30` | uitgang 1 of 2 zo lang aan, wat er ook bij `INUIT` staat |
| `herhaal-3` | tekst precies 3 keer voorbij, 1 tot en met 50. Alleen `voorrang` komt ertussen, daarna begint hij opnieuw |
| `helder-10` | helderheid 1 tot en met 10, alleen voor deze melding. Feller = meer stroom |
| `nacht` | lichtkrant, relais en uitgangen werken ook in het donker |
| `stil` | de leds flitsen niet |
| `led-indicatie` | alleen de leds, 3 keer traag. De andere woorden tellen dan niet |

## Aansluiten

![Aansluitschema](../print/P2000-print-v2.0-aansluiten-lichtkrant.png)

[Aansluitschema als PDF](../print/P2000-print-v2.0-aansluiten-lichtkrant.pdf) · [Print solderen](../print/README.md)

| Op de print | Klein: MAX7219-module 1 | Groot: ledprint 1, kant van IC12 |
| --- | --- | --- |
| `GND` | `GND` | GND |
| `DATA` | `DIN` | data in (pin 2 van IC12) |
| `CS` | `CS` | strobe (pin 1 van IC12) |
| `CLK` | `CLK` | klok (pin 3 van IC12) |

| Wat | Klein | Groot |
| --- | --- | --- |
| Voeding van 5V | minstens 3 A | 10 A of meer voor 4 ledprints |
| Voeding van 12 of 24V | via een converter naar 5V, 5 A | alleen voor 1 ledprint, eerst meten |
| Volgende module | uitgang van module 1 naar ingang van module 2 | `D_OUT`, `STR_OUT` en `CP_OUT` naar data, strobe en klok |

In de [voorkant van Groot](voorkant-groot/README.md) zitten de 4094-chips onder. Van voren gezien hangt de eerste ledprint dan rechts, van achter gezien links. Zet daarbij `MATRIX_OMGEKEERD` op `1`.

**Let op**

- **De print krijgt 5V op de klem `5/12V IN`, met JP2 op stand `5V`.** Zie [JP1 en JP2](../print/README.md#jp1-en-jp2).
- De 5V van de leds komt **direct van de verdeelklemmen**, niet via de print. Elke module of ledprint krijgt een eigen rood en zwart paar, van 0,75 mm² of dikker.
- **Voeding van 12 of 24V:** zet er een converter naar 5V tussen. Rood is de ingang, geel is +5V. Meet eerst 5V aan de uitgang. Zet nooit twee converters parallel.
- **Groot:** plaats C5 (1000 µF) op de print. Die vangt de stroompieken van de leds op. Houd de draad van de verdeelklemmen naar de print kort, hoogstens 20 cm. Lukt dat niet, of flikkeren 4 ledprints toch, zet dan ook een elco van 1000 µF op de verdeelklemmen, met de lange poot aan +5V.
- Gebruik 1 voeding voor de print en de leds, zodat alles tegelijk aan en uit gaat.
- **Groot: nooit 5V op de ledprints zonder werkende ESP.** Leds kunnen dan blijven branden en stukgaan.
- **Haal JP1 eraf voordat je USB insteekt.**
- **Nooit 5V op een pin van de ESP**, ook niet bij IN/UIT. Hij kan maar 3,3V hebben.
- **Geen 230V op de print, en geen 24V op `5/12V IN`.**
- **Lamp of zoemer:** op `COM` en `NO` van de klem `LAMP/AMP`, met een eigen voeding en zekering. Hoogstens 30V en 5 A. De led `UITGANG AAN` brandt als het relais aan is.
- Groot: begin met 1 ledprint en meet de stroom met de opdracht `matrix` voordat je de voeding kiest.

### Zekeringen

| Waar | Zekering |
| --- | --- |
| Rode draad naar `5/12V IN` van de print | 2 A |
| Rode draad naar elke module (Klein) | 2 A per stuk |
| Rode draad naar elke ledprint (Groot) | 3 A per stuk, voorlopig: meet eerst de stroom |
| Rode draad vóór de converter, bij 12 of 24V | 3 A traag |
| Plus van de lamp of zoemer | passend bij de lamp, hoogstens 5 A |

Zet ze vlak bij de verdeelklemmen, en die van de converter vlak bij de voeding. Een zekeringblok met vlakzekeringen is het handigst.

### Pinnen

Handig voor een breadboard: bouw hem precies zo op als op de print.

| Onderdeel | Pin van de ESP32-C3 | Hoe |
| --- | --- | --- |
| data | GPIO 21 | via de 74AHCT125 en 100 Ω |
| CS of strobe | GPIO 2 | via de 74AHCT125 en 100 Ω, met 10 kΩ van GPIO 2 naar 3V3 |
| klok | GPIO 4 | via de 74AHCT125 en 100 Ω, met 10 kΩ van GPIO 4 naar GND |
| relais | GPIO 10 | laag = aan, via Q1 en Q2 |
| LED `UITGANG AAN` | - | via 1 kΩ naast de spoel van het relais |
| LED `5V OK` | - | via 1 kΩ tussen 5V en GND |
| LED 1 (MQTT) | GPIO 1 | via 220 Ω, korte poot aan GND |
| LED 2 (ntfy) | GPIO 20 | via 220 Ω, korte poot aan GND |
| LDR | GPIO 3 | tussen 3V3 en GPIO 3, met 10 kΩ van GPIO 3 naar GND |
| IN/UIT 1 en 2 | GPIO 7 en 0 | via 1 kΩ, met 10 kΩ van de pin naar GND |
| scherm | GPIO 5 (SCL), 6 (SDA) | voeding 3V3 |

## Instellingen

In `config.h` vul je alleen dit in:

| Instelling | Klein | Groot |
| --- | --- | --- |
| `MATRIX_MODULES` | 1 strip van 4-in-1 = `4`, 3 strips = `12` | 1 ledprint = `5`, 2 = `10`, 4 = `20` |
| `MATRIX_OMGEKEERD` | - | `1` in de 3D-geprinte voorkant |

De helderheid stel je in met de opdracht `helder 5`, die onthoudt hij.

Alleen als het nodig is, zet je een van deze regels erbij. De standaard staat in `standaard.h`:

| Instelling | Klein | Groot | Wat |
| --- | --- | --- | --- |
| `MATRIX_HELDER` | `2` | `7` | helderheid 1 tot en met 10, feller = meer stroom |
| `MATRIX_OMGEKEERD` | `0` | `0` | `1` = beeld 180° draaien |
| `MATRIX_SCROLL_MS` | `40` | `50` | snelheid, lager is sneller |
| `MATRIX_KLOK` | `1` | `1` | `0` = geen klok |
| `MELDING_HERHALEN` | `1` | `1` | `0` = 1 keer voorbij |
| `MELDING_MINUTEN` | `1` | `1` | zo lang loopt een melding rond, `0` = blijven lopen |
| `MATRIX_INDELING` | - | `0` | tekst onleesbaar? Probeer `2`, `8` en `10` |
| `MATRIX_NAAD` | - | `0` | `1` = ruimte tussen de blokken telt mee |

De overige instellingen staan bij [verbinding](../docs/verbinding.md#instellen).

## Opdrachten

Naast die voor [alle bordjes](../docs/berichten.md#alle-bordjes):

| Opdracht | Wat |
| --- | --- |
| `test` | testoproep nadoen |
| `debug <tekst>` | debugbericht nadoen |
| `melding <tekst>` | melding nadoen, met relais |
| `uitruk <tekst>` | uitruk Steenbergen nadoen, gaat voor |
| `proef <tekst>` | regionaal proefalarm nadoen, zonder relais |
| `doe krant,helder-10,herhaal-3 Proef` | zelf woorden kiezen en proberen |
| `matrix` | 3 seconden alles aan, dan op elk blok zijn nummer |
| `helder 5` | helderheid 1 tot en met 10, wordt onthouden |

## Problemen

| Wat je ziet | Wat je doet |
| --- | --- |
| Led `5V OK` blijft uit | kijk naar de voeding, de zekering en JP2 |
| Lichtkrant donker | is het licht genoeg? Kijk met `ldr` en `status` |
| Groot: tekst onleesbaar op alle prints | probeer `MATRIX_INDELING` 0, 2, 8 en 10 |
| Groot: vanaf 1 print gaat het mis | controleer `STR_OUT`, `CP_OUT` en `D_OUT` van de print ervoor |
| `matrix`: links staat geen 1 | `MATRIX_MODULES` of de volgorde van de prints klopt niet |
| Willekeurige leds of flikkeren | GND naar module 1, kortere draden, controleer U1 en de voeding |
| Tekst op zijn kop | zet `MATRIX_OMGEKEERD` op `1` |
| Start steeds opnieuw | voeding te zwak of draden te dun, zet de helderheid lager |
| Scherm blijft zwart | staat er `GND VCC SCL SDA` op het scherm? Het logboek zegt bij het starten `OLED gevonden` |
| Scherm: sneeuw of een rare rand | zet `SCHERM` op `1` (0,96 inch) of `2` (1,3 inch) |
| Ingang reageert niet | staat `INUIT_1` of `INUIT_2` op `3`? |
