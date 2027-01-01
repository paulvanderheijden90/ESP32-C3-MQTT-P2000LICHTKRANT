# Voorkant voor Lichtkrant Groot

Zwarte voorplaat om te 3D-printen, voor in een gat in de plank. De ledprints klikken er van achter in. De 2 leds en de LDR steek je er van achter in. Van voren ligt er een rode plaat plexiglas van 4 mm in, gelijk met de voorkant.

![Voorkant voor 20 schermen](img/voorkant.png)

**In 3D bekijken:** download de map `3d/voorkant` of `3d/proefstuk` en open `index.html` in je browser (internet nodig). Je kunt het model draaien, inzoomen en uit elkaar halen.

- Render van de voorkant: [render-voorkant.png](img/render-voorkant.png)
- Render van het proefstuk, stap voor stap: [render-proefstuk.png](img/render-proefstuk.png)

## Maten

| | 5 schermen (1 ledprint) | 10 schermen (2 ledprints) | 20 schermen (4 ledprints) |
| --- | --- | --- | --- |
| Buitenmaat | 302,6 × 124,6 mm | 531,2 × 124,6 mm | 988,4 × 124,6 mm |
| **Gat in de plank** | **280 × 102 mm** | **509 × 102 mm** | **966 × 102 mm** |
| **Plexiglas, 4 mm dik** | **234 × 61 mm** | **462 × 61 mm** | **920 × 61 mm** |
| Uitsteek voor de plank | 5,7 mm | 5,7 mm | 5,7 mm |
| Schroeven en dopjes | 10 | 18 | 30 |
| Koppelstukjes | 4 | 12 | 24 |

Leg de delen eerst tegen elkaar en meet de opening na. Zaag en bestel daarna pas.

## Printen

De bestanden zijn klaar voor een bed van 256 × 256 mm. Zet skirt en brim uit: een bed is tot 252 mm diep. De dopjes en koppelstukjes liggen er al bij.

**Kies 3MF of STL.** In `3mf/` staan dezelfde bedden als 1 bestand, met de witte tekst al op zijn plek en de supportinstellingen erin. Dat is handig voor een Bambu-printer met meer kleuren, zie [Zwart en wit in 1 print](#zwart-en-wit-in-1-print). De STL's in `stl/` zijn voor 1 kleur, met losse letters.

**Eerst testen:**

- **Verbinding:** print `stl/verbinding/alles-in-1.stl`, 1 keer, zonder support. Dat zijn 2 plaatjes en 4 koppelstukjes. Leg de plaatjes tegen elkaar met de voorkant naar beneden en druk 2 koppelstukjes erin tot ze klikken.
- **Clips:** print `stl/proefstuk/alles-in-1.stl`, 1 keer, met koppelstukjes erbij. Klik de ledprint er een paar keer in en uit: hij mag niet rammelen. Duw een clip naar buiten: na 1,9 mm komt hij tegen de aanslag. De clips zijn geprint en passen goed (31 december 2026).

![Proefstuk van achter](img/proefstuk.png)

**5 schermen:** print `stl/5-schermen/alles-in-1.stl`, 1 keer.

**10 schermen:** print deze 2 bedden, elk 1 keer. Op 1 bed past het niet.

| Bestand | Wat |
| --- | --- |
| `stl/10-schermen/bed-1.stl` | deel 1 (met de 2 leds), deel 4 (met de LDR), 10 dopjes en 9 koppelstukjes |
| `stl/10-schermen/bed-2.stl` | deel 2, deel 3, 10 dopjes en 9 koppelstukjes |

**20 schermen:** print deze 4 bedden, elk 1 keer.

| Bestand | Wat |
| --- | --- |
| `stl/20-schermen/bed-1.stl` | deel 1 (met de 2 leds), deel 7 (met de LDR), 10 dopjes en 9 koppelstukjes |
| `stl/20-schermen/bed-2.stl` | deel 2, deel 3, 10 dopjes en 9 koppelstukjes |
| `stl/20-schermen/bed-3.stl` | deel 4, deel 5, 10 dopjes en 9 koppelstukjes |
| `stl/20-schermen/bed-4.stl` | deel 6 |

Liggen er 2 delen op een bed, dan ligt het laagste nummer vooraan. Schrijf de nummers meteen achterop: de delen lijken op elkaar, maar zijn niet gelijk.

Kleiner bed? In de map `los/` staat elk deel apart, dat past op 180 × 180 mm. Losse dopjes staan in `stl/dopjes.stl` (10 stuks), losse koppelstukjes in `stl/koppelstukjes.stl` (27 stuks).

![Bed 1 voor 20 schermen](img/bed-1.png)

## Instellingen

Zwart PETG, 0,2 mm, 4 wanden, voorkant op het bed. **Zet support aan, alleen vanaf het bed.** Dat is nodig onder de rand waar het plexiglas op ligt. De koppelstukjes hebben geen support nodig. Haal ook het support uit de schroefgaten en tussen clip en aanslag, anders kan de clip niet veren. PLA kan, maar de clips breken dan sneller.

## Zwart en wit in 1 print

Voor een Bambu-printer met 2 nozzles en AMS, zoals de X2D. PETG voor de voorkant, PLA voor de bovenste laagjes van het support: die twee plakken niet aan elkaar, dus het support laat makkelijk los.

1. Kies de printer en zet de filamenten in deze volgorde: **1 = zwart PETG** en **2 = wit PETG** (linker nozzle), **3 = PLA** (rechter nozzle). Doe dat ook bij een bed zonder tekst.
2. Open het bestand uit `3mf/`. De melding dat het niet van Bambu Lab komt, klopt.
3. Controleer het support: alleen vanaf het bed, base = filament 1, interface = filament 3, top Z distance 0, 3 interface layers, interface spacing 0. Zet de prime tower aan, skirt en brim uit, 4 wanden, textured PEI op 70 °C.
4. Slice en kijk in de preview of de tekst wit is en het support klopt. Draai het model niet: met 2 nozzles is het bed 235,5 × 256 mm.

Andere tekst: maak de STL van het bed (`deel = "bed1"`) en van de tekst op dat bed (`deel = "wit1"`) opnieuw en open ze samen als 1 object met meerdere onderdelen.

## Witte letters

Alleen nodig als je de STL's print. Bij de 3MF-bestanden zit de tekst er al in.

Onder het scherm staat BRANDWEER STEENBERGEN, in letters van 8,6 mm hoog. De letters print je los en druk je erin, net als de dopjes.

1. Print `stl/letters.stl`, 1 keer, in wit PETG, 0,2 mm, zonder support. Dat zijn alle 20 letters, voor 5, 10 en 20 schermen. De kant die je ziet ligt op het bed.
2. Zet in de voorkant geen support in de uitsparingen van de letters (support blokkeren in je slicer). In de gaatjes van A, B, D en R staan kleine zwarte eilandjes: maak het bed goed schoon en kijk of die in de eerste laag blijven plakken.
3. Druk de letters van voren in de uitsparingen. Zit er een los, zet hem dan vast met een klein beetje lijm.

Andere tekst: verander `tekst` in `voorkant.scad`, alleen hoofdletters en cijfers. Maak daarna ook de letters opnieuw met `deel = "letters"`. Geen tekst: zet `tekst` op `""`. De vorm en de speling staan in `letters.scad`, dat bestand hoort in dezelfde map.

## In elkaar zetten

![Achterkant voor 5 schermen](img/5-schermen.png)

![Achterkant voor 10 schermen](img/10-schermen.png)

1. Leg de delen met de voorkant naar beneden op een vlakke tafel, op nummer. Van achter gezien zit deel 1 links. Schuif ze strak tegen elkaar en druk bij elke naad 4 koppelstukjes van bovenaf in de uitsparingen tot ze klikken. Ze zijn allemaal gelijk en mogen met beide kanten boven.

   ![Koppelstukjes](img/verbinding.png)

2. **Leds (5 mm):** duw ze van achter in de 2 ronde gaten, tot ze niet verder gaan. De led steekt niet uit. Aan de voorkant zie je een gat van 3 mm. De houder is 6 mm hoger dan de led: doe eerst een randje dikke lijm of hotmelt om het kraagje, laat dat hard worden en vul dan de rest. Test de led eerst.
3. **LDR:** duw hem van achter in het ovale gat aan de andere kant. De platte kanten van de LDR horen boven en onder. De LDR kijkt naar voren, de pootjes naar achter.
4. **Ledprints:** de schermen moeten recht voor de vensters zitten, de print kan 0,8 mm naar links en rechts. De 4094-chips zitten aan de onderkant. De eerste print, met de draden naar de ESP, zit van achter gezien links, bij de 2 leds. Per ledprint zitten er 3 clips boven en 3 onder, naast de aansluitingen. Zet de bovenrand onder de clips en druk dan de onderkant vast, clip voor clip. De print rust op de ribbels naast de onderste clips, die dragen het gewicht. De clips drukken licht tegen de rand van de print, zodat hij vast zit. Eruit: duw de clips onder naar buiten, tot tegen de aanslag, en kantel de print omhoog.
5. Schuif het geheel in het gat en schroef het vast met schroeven van 3 mm met platte kop (kop hoogstens 6,6 mm). Druk de dopjes erin, gladde kant naar voren.
6. Leg het plexiglas er als laatste in, met een paar stukjes dun dubbelzijdig tape van 3 mm breed op de rand. Geen secondelijm: die maakt plexiglas wit.

Zet in `config.h` `MATRIX_OMGEKEERD` op `1`, want de prints zitten met de chips onder. Zet `MATRIX_MODULES` op het aantal schermen: `5`, `10` of `20`.

![Doorsnede met de clips](img/klik.png)

De print zit in een eigen [kastje](../../kastje/README.md).

## Aanpassen

Open `voorkant.scad` in [OpenSCAD](https://openscad.org), kies `blokken` (5, 10 of 20) en `deel` (`1` t/m `7`, `bed1` t/m `bed4`, `proefstuk`, `verbinding`, `koppels` of `letters`), en maak een nieuwe STL. Met `deel = "controle"` zie je of er iets botst, ook met de draden en stekkers achter de ledprint: het beeld moet leeg zijn.

| Klopt niet | Verander |
| --- | --- |
| Led te strak of te los | `led_klem`, nu 0,05 mm per kant |
| Bakje voor de lijm te hoog of te laag | `led_lijm`, nu 6 mm |
| LDR te strak of te los | `ldr_klem`, nu 0,1 mm per kant |
| Dopje te los of te strak | `dop_klem`, nu 0,1 mm |
| Koppelstukje te strak of te los | `staart_ruim`, nu 0,1 mm per kant |
| Koppelstukje klikt te zwaar of te licht | `staart_klik`, nu 0,25 mm |
| Letters te strak of te los | `letter_klem` in `letters.scad`, nu 0 mm. Strakker: -0,05, losser: 0,05 |
| Clip zit voor een draad of stekker | `klik_onder` en `klik_boven`, in mm vanaf het begin van de ledprint |
| Clips te zwaar of te licht | `klik_dik`, nu 1,6 mm (dunner = lichter) |
| Print zit te los of te strak tussen de clips | `klik_druk`, nu 0,3 mm per kant (hoger = strakker) |
| Print schiet los of gaat er niet in | `klik_haak`, nu 1,4 mm, altijd kleiner dan `klik_stop` |
| Clip kan niet ver genoeg open, of juist te ver | `klik_stop`, nu 1,9 mm |
| Print past niet tussen de ribbels | `ribbel_ruim`, nu 0,2 mm per kant |

Nagemeten: ledprint 226 × 86,6 × 1,6 mm, scherm 53 × 38 mm, 45,72 mm van scherm tot scherm, 13 mm van de voorkant van een scherm tot de print, 19 mm van scherm tot rand aan de chipkant en 14 mm aan de andere kant.
