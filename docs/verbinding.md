# Verbinding

Dit is voor alle drie de producten gelijk. De code staat in `algemeen.h` en `bijwerken.h`. Wat het product zelf doet, staat bij [lichtkrant](../lichtkrant/README.md) en [spreker](../speaker/README.md).

## Hoe het werkt

```
                                   ┌─> MQTT (EMQX Cloud) ─┐
Pi: ontvanger ─────────────────────┤                      ├──> lichtkrant
                                   └─> ntfy, kanaal 1 ────┘

                                   ┌─> MQTT (EMQX Cloud) ─┐
Pi: ontvanger ─> spraakprogramma ──┤                      ├──> spreker
                                   └─> ntfy, kanaal 2 ────┘
```

- Elke melding komt via twee wegen. De eerste die binnen is telt, de tweede wordt overgeslagen. Valt één weg uit, dan werkt de andere door.
- Een lichtkrant krijgt de tekst en een lijstje woorden (`doe`) met wat hij moet doen. De spreker krijgt kant-en-klaar geluid.
- De testoproep van elke 5 minuten komt via ntfy maar 1 keer per uur.
- Staat thuis de hele Pi uit, dan ziet het bordje dat niet: hij blijft `online` denken. De tijd achter `MQTT` op het schermpje van een lichtkrant loopt dan achter.

De ontvanger op de Pi en de logins horen niet bij deze repo. Je eigen logins vul je in `geheim.h` in.

## Instellen

| Bestand | Wat | Waar |
| --- | --- | --- |
| `geheim.h` | wifi, logins en kanaalnaam | op je eigen computer en in de privé-repo, **nooit hier** |
| `config.h` | jouw keuzes | voorbeeld in deze repo. Bewaar je eigen versie als je later een nieuwe ZIP downloadt |
| `standaard.h` | alle andere waarden, hoef je niet aan te passen | in deze repo |

Bij een upload via USB bewaart het bordje alles. Een update van GitHub gebruikt wat er bewaard is. Verander je een instelling, dan moet dat dus 1 keer via USB.

**Zelf invullen in `geheim.h`**

| Instelling | Wat |
| --- | --- |
| `WIFI_SSID`, `WIFI_PASSWORD` | wifi, alleen 2,4 GHz |
| `APPARAAT` | eigen naam van dit bordje, elke naam maar 1 keer gebruiken |
| `MQTT_HOST` | adres van de broker, leeg = MQTT uit |
| `MQTT_USER`, `MQTT_PASS` | EMQX-login, let op hoofdletters |
| `NTFY_TOPIC` | lichtkrant: gelijk aan `NTFY_URL` van de ontvanger. Spreker: gelijk aan `NTFY_URL` van het spraakprogramma, een ander kanaal. Houd ze geheim |

**Kiezen in `config.h`**

| Instelling | Standaard | Wat |
| --- | --- | --- |
| `PRODUCT` | `KLEIN` | `KLEIN`, `GROOT` of `SPREKER` |
| `MATRIX_MODULES` | `12` of `20` | [lichtkrant](../lichtkrant/README.md#instellingen): aantal modules |
| `MATRIX_OMGEKEERD` | `0` | Groot: `1` in de 3D-geprinte voorkant |
| `VOLUME` | `40` | [Spreker](../speaker/README.md#instellingen-op-de-esp): 0 tot en met 100 |
| `VERSTERKER` | `2` | Spreker: `2` = versterker aan zolang het licht is, `1` = alleen bij een melding, `0` = altijd aan |

**Alleen als het nodig is**

Dit staat in `standaard.h`. Wil je iets anders, zet dan een regel in `config.h`, bijvoorbeeld:

```cpp
#define LICHTSENSOR 0
```

| Instelling | Standaard | Wat |
| --- | --- | --- |
| `LICHTSENSOR` | `1` | `0` = altijd aan, ook in het donker |
| `LDR_LICHT`, `LDR_DONKER` | `1000`, `700` | grens licht en donker, meten met opdracht `ldr` |
| `DONKER_SEC` | `30` | zo lang donker voordat hij uitgaat. In het logboek staat het meteen |
| `SCHERM` | `1` | `1` = 0,96 inch (SSD1306), `2` = 1,3 inch (SH1106), `0` = geen. Zit er geen op, dan merkt hij dat zelf |
| `INUIT_1`, `INUIT_2` | `0`, `0` | pin 7 en 0. `0` = doet niets uit zichzelf, `1` = uitgang bij elke melding, `2` = uitgang bij voorrang (Spreker: zolang hij spreekt), `3` = knop of sensor |
| `UITGANG_SECONDEN` | `15` | zo lang gaan de uitgangen aan |
| `MAX_OUD_SEC` | `300` (Spreker `120`) | een melding die later binnenkomt wordt overgeslagen |
| `UPDATE_AAN` | `1` | `0` = nooit zelf bijwerken |
| `NTFY_AAN` | `1` | `0` = alleen MQTT |
| `MQTT_LOG` | `1` | `0` = logboek alleen via USB |

## Leds

| LED 1 en LED 2 | Betekenis |
| --- | --- |
| LED 1 aan | verbonden met MQTT |
| LED 2 aan | verbonden met ntfy |
| allebei uit | wel wifi, geen verbinding |
| allebei rustig knipperen | geen wifi |
| om en om knipperen | hij haalt een update op |
| 10 seconden snel flitsen | er komt een bericht binnen |
| 3 trage flitsen | testoproep (alleen de lichtkranten) |

De blauwe led op het bordje zelf (pin 8) doet precies hetzelfde als LED 1. Zo zie je de status ook als de ESP los draait, zonder print. Een Super Mini met een kleurenled op pin 8 laat dit niet zien.

## Bijwerken

Bij elke start, en als de wifi terugkomt, kijkt het bordje eerst op GitHub, op de branch `update` in de map van zijn eigen product (`klein`, `groot` of `spreker`). Daarna pas verbindt het met MQTT en ntfy.

- Niets nieuws: dat duurt een paar seconden.
- Wel iets nieuws: ophalen duurt ongeveer een minuut, daarna herstart hij. **Meldingen in die tijd mist hij.**
- Tijdens het ophalen knipperen LED 1 en LED 2 om en om. Op het OLED en de lichtkrant staat hoe ver hij is. Bij Lichtkrant Groot komt dat om de 10% even in beeld: tussendoor is hij donker, anders blijft er een kolom branden.
- Loopt er nog een melding, dan wacht hij 5 minuten.
- **Haal na een update de stroom er niet meteen af.** Achter de versie op het scherm staat dan een `?`: hij is dan nog op proef. Valt de stroom in die tijd weg, dan komt de vorige versie terug. Na ongeveer een halve minuut met verbinding is hij definitief.
- De nieuwe versie moet binnen 10 minuten verbinding hebben. Lukt dat niet of loopt hij vast, dan start de vorige weer. Na 2 mislukte pogingen slaat hij die versie over.
- Valt de wifi steeds weg, dan kijkt hij hoogstens elke 10 minuten.
- Nu meteen: opdracht `update`. De uitslag staat bij `status`.

Een bordje dat maanden aan staat kijkt dus niet vanzelf. Stuur dan `update`.

## Berichten en opdrachten

Alle kanalen, voorbeelden van elk bericht en alle opdrachten staan in [berichten.md](berichten.md). In het kort, op de Pi:

```bash
mosquitto_sub -t esp/status/esp_lichtkrant_kazerne              # venster 1: meelezen
mosquitto_pub -t esp/cmd/esp_lichtkrant_kazerne -m "status"     # venster 2: opdracht sturen
```

Vul de naam van jouw bordje in (`APPARAAT`). In de seriële monitor werken dezelfde opdrachten: 115200 baud, regeleinde *Newline*.

## Wat hij zelf oplost

| Storing | Wat hij doet |
| --- | --- |
| wifi weg | verbindt vanzelf, na 2 minuten begint hij helemaal opnieuw |
| MQTT weg | probeert steeds opnieuw, met 5 tot 60 seconden ertussen |
| ntfy weg | probeert het elke 5 seconden |
| programma staat 30 seconden stil | herstart (watchdog) |
| netwerktaak staat 5 minuten stil | herstart |
| een uur geen MQTT en geen ntfy | herstart |
| te weinig geheugen voor een bericht | slaat dat bericht over in plaats van vast te lopen |

De reden van de laatste start staat bij `info`.

## Problemen

| Wat je ziet | Wat je doet |
| --- | --- |
| `geen instellingen in dit bordje` | `geheim.h` ontbreekt: maak hem en upload 1 keer via USB |
| `nog geen update op GitHub (404)` | de repo is niet openbaar, of er is nog geen versie gebouwd |
| `past niet, upload 1 keer via USB` | dit bordje heeft een andere indeling van het geheugen |
| allebei de leds knipperen | controleer naam en wachtwoord van de wifi, en of het 2,4 GHz is |
| MQTT: code 4 of 5 | `MQTT_USER` of `MQTT_PASS` klopt niet |
| MQTT: code -2 | broker niet bereikbaar: laat de wifi poort 8883 toe? |
| `melding is te oud` | de melding kwam te laat binnen, of de klok op de Pi loopt fout |
| lichtkrant toont geen start of storing van de Pi | de code op het bordje is niet de laatste: 1 keer uploaden via USB |
| twee bordjes reageren tegelijk | ze hebben dezelfde `APPARAAT` |

## Code veranderen

| Bestand | Gebruikt door |
| --- | --- |
| `algemeen.h`, `bijwerken.h`, `mqtt_ca.h` | alle drie |
| `pinnen.h` | alle drie, hoort bij print v2.0 |
| `config.h`, `standaard.h` | alle drie |
| `lichtkrant.h` | Klein en Groot |
| `klein.h` | Klein |
| `groot.h`, `ledprint.h` | Groot |
| `spreker.h` | Spreker |

Een wijziging in de gedeelde bestanden raakt alle drie. Probeer hem eerst via USB op 1 bordje. Verhoog daarna `VERSIE` in `p2000.ino`, dan halen de bordjes het op.

Blijft `VERSIE` gelijk, dan komt nieuwe code alleen via USB op een bordje. Ook als er op GitHub iets veranderd is.

Bekende beperking: bij ntfy controleert het bordje het certificaat van de server niet, bij MQTT en updates wel.
