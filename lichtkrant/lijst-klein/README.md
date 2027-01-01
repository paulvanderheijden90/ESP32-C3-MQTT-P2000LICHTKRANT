# Lijst voor Lichtkrant Klein

> **Nog niet geprint.** De maten zijn alleen in het model gecontroleerd. Print eerst `stl/los/lichtkrant_part1.stl` en pas een module.

Zwarte lijst voor 3 × MAX7219 4-in-1 (FC-16), om aan de muur te hangen of op een plank te schroeven. Buitenmaat 403,5 × 50,6 × 30 mm. Achter de modules is 13 mm ruimte voor draden.

![Lichtkrant](img/lichtkrant.png)

De modules klikken vast. Rechtsonder zitten 2 ledjes (3 mm), linksonder de LDR.

## Printen

| Bestand | Wat |
| --- | --- |
| **`stl/lijst-alles-in-1.stl`** | alles op 1 bed: 254,1 × 209,6 mm. Zet skirt en brim uit |
| `stl/los/lichtkrant_part1.stl` | rechts, met ledjes |
| `stl/los/lichtkrant_part2.stl` | midden (2 losse latjes) |
| `stl/los/lichtkrant_part3.stl` | links, met LDR |
| `stl/los/lichtkrant_back1.stl`, `lichtkrant_back2.stl` | achterplaten (printbed van minstens 210 mm) |

Zwart PETG of PLA, 0,2 mm, 4 wanden, 20 % vulling, zonder support. Leg de voorkant op het bed; de achterplaten met de vlakke kant. Print eerst `part1` en kijk of een module goed klikt.

![Op het printbed](img/printbed.png)

## In elkaar zetten

![Opbouw](img/opbouw.png)

1. Haal de haakse pinnen van de modules en verbind ze met 5 korte draadjes. Soldeer de draden van de ESP32 direct op de eerste module.
2. Leg de 3 frame-delen met de voorkant naar beneden tegen elkaar, met 2 stukjes filament (3 mm) in elke naad.
3. Druk de modules van achter in het frame tot ze klikken.
4. Steek de ledjes en de LDR van achter in hun gat. Zet de LDR vast met een drupje lijm.
5. Haal de draden door een kabelgat in de achterplaat (40 × 20 mm) of door de opening in de zijkant (18 × 8 mm).
6. Schroef de achterplaten vast met 16 verzonken schroeven van 3 × 12 mm. De kapjes wijzen naar binnen, de brede kant van de sleutelgaten naar beneden (de kant van de ledjes).

## Ophangen

- **Aan de muur:** 2 schroeven van 4 mm, precies 300 mm uit elkaar en waterpas, kop maximaal 8 mm breed en 4 mm hoog. Laat de kop 3 mm uitsteken, hang de lichtkrant erover en laat hem 8 mm zakken.
- **Op een plank:** schroef van achter door de plank en de achterplaat (3 mm schroeven, plankdikte + 12 mm) in plaats van stap 6.

Een module eruit halen: duw de haakjes van achter met een schroevendraaier naar buiten.

## Aanpassen

Open `lichtkrant_frame.scad` in [OpenSCAD](https://openscad.org). Meet vooral de dikte van je modules na (`mod_h`, standaard 12 mm), anders klikken ze niet goed. De ruimte voor draden is `wire_gap`.

De print zit in een eigen [kastje](../../kastje/README.md).
