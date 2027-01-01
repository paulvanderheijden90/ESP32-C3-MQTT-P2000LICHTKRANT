# Spreker

Alles wat alleen bij de spreker hoort. Wifi, MQTT, ntfy en leds staan in [verbinding.md](../docs/verbinding.md), voorbeelden van alle berichten in [berichten.md](../docs/berichten.md).

## Wat doet hij

```
P2000/melding ──> speaker/pi/p2000_spraak.py ──> MQTT en ntfy ──> ESP32-C3 ──> versterker ──> 4 speakers
```

| Bericht | Wat je hoort | `IN/UIT` met keuze `1` |
| --- | --- | --- |
| uitruk Steenbergen | riedeltje of kazerne-alarm (`TOON_AAN`), dan 2 keer de tekst | aan |
| regionaal proefalarm | 4 piepjes, dan 2 keer een vaste zin | **uit** |

- Alle meldingen staan op `P2000/melding`. Een uitruk van Steenbergen (`brwstb`) en het regionale proefalarm (`proef`) leest hij voor, de rest niet. Ook een melding met alleen `homealarm` niet.
- Zelf iets laten voorlezen: stuur `melding <tekst>` naar `esp/cmd/spreker`.
- Het geluid komt via MQTT. Is dat niet compleet, dan haalt hij het na ongeveer 2,5 seconden bij ntfy op.
- De 12 V van de versterker gaat aan zodra er een melding binnenkomt en 5 seconden na het spreken weer uit.
- **Donker** (30 seconden): hij blijft stil, **ook bij een uitruk**. De melding komt later niet alsnog.
- Meldingen ouder dan 2 minuten leest hij niet meer voor. Een melding duurt hoogstens 17 seconden.

## Aansluiten

![Aansluitschema](../print/P2000-print-v2.0-aansluiten-spreker.png)

[Aansluitschema als PDF](../print/P2000-print-v2.0-aansluiten-spreker.pdf) · [Print solderen](../print/README.md)

| Van | Naar |
| --- | --- |
| Voeding 12 V, 5 A | zekering 5 A traag in de plus, dan naar 2 lasklemmen: +12V en GND |
| Lasklem +12V | `5/12V IN` + en `COM` van de klem `LAMP/AMP` |
| Lasklem GND | `5/12V IN` - en de min van de versterker |
| `NO` van de klem `LAMP/AMP` | plus van de 12V-ingang AK170: kabel van minstens 2 × 1,5 mm², plug 5,5 × 2,1 mm |
| Jack van de PCM5102 | tulpingang AK170, kabel 3,5 mm jack naar 2 × tulp |
| Versterker links | speaker 1 en 2 parallel, plus aan plus |
| Versterker rechts | speaker 3 en 4 parallel, plus aan plus |

**Eerste keer aanzetten, in deze volgorde:**

1. ESP eruit, JP1 en JP2 eraf, versterker los. Zet de 12 V aan.
2. Meet tussen `VO+` en `GND` en draai aan het schroefje van de buck-module tot er **5,0 V** staat.
3. Zet de 12 V uit. Zet JP2 op stand `12V` (rechter 2 pinnen), dan de ESP erin en als laatste JP1 erop. Het programma moet al op de ESP staan.
4. Zet de 12 V aan en stuur de opdracht `versterker 10`. Het relais klikt. Meet plus en min van de versterkerplug.
5. Klopt dat, steek dan pas de plug in de versterker.

**Let op**

- **Meet plus en min voordat je de 12 V aansluit.** Bij omdraaien brandt de zekering niet altijd door.
- **JP2 nooit op stand `5V`**: dan gaat de 12 V naar de ESP en die gaat stuk.
- **Nooit 24 V.** De buck-module kan hoogstens 20 V hebben en de versterker is voor 12 V.
- **Op `COM` staat bij de spreker altijd 12 V**, op `NO` alleen bij een melding. Laat `NC` leeg.
- **Altijd een zekering van 5 A traag** in de rode draad van de 12 V. Zie [veiligheid](../print/README.md#veiligheid).
- Haal JP1 eraf voordat je USB insteekt.
- Per kanaal precies 2 speakers van 8 Ω (samen 4 Ω). Verbind de min van een speaker nooit met GND, en links nooit met rechts.
- **Nooit 5V op de pin van IN/UIT**, en geen 230V op de print.
- Houd de 12V van de spreker en de 5V van een lichtkrant gescheiden.
- Test de versterker los: 12V-plug eruit en er weer in. Gaat hij niet vanzelf aan, zet dan `VERSTERKER` op `0`.

### Pinnen

Handig voor een breadboard: bouw hem precies zo op als op de print.

| Onderdeel | Pin van de ESP32-C3 | Hoe |
| --- | --- | --- |
| PCM5102 `BCK` | GPIO 4 | direct, met 10 kΩ van GPIO 4 naar GND |
| PCM5102 `LCK` | GPIO 21 | direct |
| PCM5102 `DIN` | GPIO **2** | direct, met 10 kΩ van GPIO 2 naar 3V3 |
| PCM5102 `VIN` / `GND` en `SCK` | - | 5V / GND |
| relais voor de versterker | GPIO **10** | laag = aan, via Q1 en Q2 |
| LED 1 (MQTT) / LED 2 (ntfy) | GPIO 1 / 20 | via 220 Ω, korte poot aan GND |
| LED `UITGANG AAN` | - | via 1 kΩ naast de spoel van het relais: brandt als het relais aan is |
| LED `5V OK` | - | via 1 kΩ tussen 5V en GND |
| LDR | GPIO 3 | tussen 3V3 en GPIO 3, met 10 kΩ van GPIO 3 naar GND |
| IN/UIT 1 en 2 | GPIO 7 en 0 | via 1 kΩ, met 10 kΩ van de pin naar GND |
| scherm | GPIO 5 (SCL), 6 (SDA) | voeding 3V3 |

## Spraakprogramma op de Pi

Staat in de map [`pi/`](pi). Dit hoeft maar op 1 Pi, voor alle sprekers samen. Draait het al van de oude repo, dan hoef je niets te doen: er is niets aan veranderd. Vervang hieronder `raspberrypi.local` door het adres van je Pi.

1. Op de Pi, controleer of hij 64-bit is (er moet `aarch64` staan) en installeer Piper:

   ```bash
   uname -m
   mkdir -p /home/pi/spreker && cd /home/pi/spreker
   python3 -m venv venv
   venv/bin/pip install piper-tts paho-mqtt numpy
   venv/bin/python -m piper_tts.download_voices nl_NL-pim-medium
   ```

2. Op je Mac, in de map `speaker/pi` van dit project:

   ```bash
   scp p2000_spraak.py config_voorbeeld.py p2000-spraak.service pi@raspberrypi.local:/home/pi/spreker/
   ```

3. Op de Pi, alleen de eerste keer. Vul `NTFY_URL` in, met dezelfde naam als `NTFY_TOPIC` van de spreker. Laat je hem leeg, dan komt het geluid alleen via MQTT:

   ```bash
   cd /home/pi/spreker
   cp -n config_voorbeeld.py config.py && nano config.py
   venv/bin/python p2000_spraak.py
   ```

4. Werkt het? Stop met Ctrl+C en laat het voortaan vanzelf starten, ook na een herstart van de Pi:

   ```bash
   sudo cp /home/pi/spreker/p2000-spraak.service /etc/systemd/system/
   sudo systemctl daemon-reload
   sudo systemctl enable --now p2000-spraak
   ```

De [ontvanger](https://github.com/paulvanderheijden90/Rpi-P2000-home) zet elke melding op `P2000/melding`.

## Instellingen op de ESP

In `config.h` vul je alleen `VOLUME` in. De andere hebben een vaste waarde in `standaard.h`. Zet er alleen een regel van in `config.h` als het nodig is. De algemene instellingen, ook IN/UIT, staan bij [verbinding](../docs/verbinding.md#instellen).

| Instelling | Standaard | Wat |
| --- | --- | --- |
| `VOLUME` | `40` | 0 tot en met 100, begin laag |
| `TOON_AAN` | `2` | vooraf: `0` geen toon, `1` kazerne-alarm, `2` riedeltje. Het proefalarm houdt bij `1` en `2` zijn piepjes |
| `HERHALEN` | `2` | zo vaak wordt de tekst voorgelezen |
| `VERSTERKER` | `1` | `1` = alleen aan bij een melding, `0` = altijd aan |
| `VERSTERKER_START_MS` | `1500` | opstarttijd. Mis je het begin: hoger |
| `VERSTERKER_NA_SEC` | `5` | zo lang blijft hij aan na het spreken |

## Instellingen op de Pi

Het spraakprogramma draait op een ander apparaat en heeft daarom een eigen bestand, `config.py`:

| Instelling | Standaard | Wat |
| --- | --- | --- |
| `NTFY_URL` | **zelf invullen** | zelfde kanaal als `NTFY_TOPIC` in `geheim.h`, **niet** dat van de lichtkranten. Leeg = alleen MQTT |
| `TEMPO` | `0.85` | lager = sneller praten |
| `PRIO_ZEGGEN` | `True` | "Prio één" vooraan |
| `VOERTUIGEN_ZEGGEN` | `True` | voertuignummers achteraan |
| `MAX_OUD_SECONDEN` | `120` | oudere meldingen overslaan |

ntfy.sh is gratis tot een aantal berichten per dag. De meldingen van de Pi tellen daarin mee.

## Opdrachten

Naast die voor [alle bordjes](../docs/berichten.md#alle-bordjes):

| Opdracht | Wat |
| --- | --- |
| `toon` | kazerne-alarm afspelen, ook in het donker |
| `riedeltje` | riedeltje afspelen, ook in het donker |
| `piepjes` | piepjes van het proefalarm, ook in het donker |
| `volume 40` | volume, wordt onthouden |
| `versterker 10` | 12 V van de versterker 10 seconden aan |
| `melding <tekst>` | voorlezen op alle sprekers. Alleen vanaf de Pi, op `esp/cmd/spreker` |

Alle sprekers krijgen hetzelfde geluid van `esp/cmd/spreker/audio`, welke naam je ook kiest.

## Problemen

| Wat je ziet of hoort | Wat je doet |
| --- | --- |
| Stil, logboek zegt `melding voorlezen` | soldeerbruggen onder de PCM5102: 1 = L, 2 = L, 3 = H, 4 = L |
| Led `5V OK` blijft uit | kijk naar de voeding, de zekering en JP2 |
| Relais klikt niet | staat JP2 op stand `12V`? Probeer `versterker 10` |
| Relais klikt, versterker krijgt geen 12 V | meet `5/12V IN`, de zekering, `COM` en `NO` |
| Stil, logboek zegt `donker` | meet met `ldr` |
| Begin van het alarm mist | `VERSTERKER_START_MS` hoger |
| Brom | aardlusfilter tussen PCM5102 en audiokabel |
| `flashgeheugen werkt niet` | `partitions.csv` moet in de map staan |
| Scherm blijft zwart | staat er `GND VCC SCL SDA` op het scherm? Het logboek zegt bij het starten `OLED gevonden` |
| Scherm: sneeuw of een rare rand | zet `SCHERM` op `1` (0,96 inch) of `2` (1,3 inch) |
| Er komt niets binnen | draait `p2000_spraak.py`? Als service: `systemctl is-active p2000-spraak`. Kijk in `spraak_log.txt` op de Pi |
