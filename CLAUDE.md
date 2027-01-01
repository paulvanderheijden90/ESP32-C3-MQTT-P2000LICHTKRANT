# Voor Claude

- Antwoord kort en in het Nederlands.
- Iets aanpassen? Eerst een voorstel, dan pas maken. Noem daarna welke bestanden Paul moet updaten en wat er in Homey moet.
- 1 programma voor 3 producten. Controleer na elke wijziging of `KLEIN`, `GROOT` en `SPREKER` alle drie compileren.
- Een hogere `VERSIE` op `main` gaat naar alle bordjes. Vraag het eerst.
- `lichtkrant/` en `speaker/`: wat bij 1 product hoort. Wat ze delen staat in `p2000/`, `print/`, `kastje/` en `docs/`.
- Het project heet P2000-ETL, de repo `ESP32-P2000-ETL`. `UPDATE_REPO` in `p2000.ino` moet gelijk zijn aan de echte naam van de repo op GitHub.
- Alleen ESP32-C3 Super Mini.
- Zet nooit `geheim.h` of wachtwoorden in deze repo: hij is openbaar.
- `docs/berichten.md` staat ook bij de ontvanger op de Pi. Houd ze gelijk.
- Programma's voor de Raspberry Pi horen niet in deze repo, alleen wat bij de bordjes hoort.
- Deze repo staat op zichzelf: geen verwijzingen naar andere of oude repo's, ook niet in de changelog.
- Print: altijd 100 mm breed, hoogte in hele centimeters.
- 3D: vraag eerst maten en foto's, teken daarna pas. Alles voor 1 printbed in 1 STL, met de losse delen erbij. Geen logo's.
- Kastje: controleer met `deel = "controle"`, dat moet leeg zijn.
- Voorkant van Groot: maten staan in `lichtkrant/voorkant-groot/README.md`. Verander ze alleen na een meting. Houd clips vrij van de soldeerpunten en controleer met `deel = "controle"` bij 5, 10 en 20 blokken.
- Verwijder oude bestanden, bewaar geen kopieën.
