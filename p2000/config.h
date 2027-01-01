// Jouw keuzes voor dit bordje. Wifi en logins staan in geheim.h.
// Iets veranderd? Upload dan 1 keer via USB. Een update van GitHub laat dit zoals het is.
#pragma once

#ifndef PRODUCT               // GitHub bouwt ze alle drie en kiest het product zelf
#define PRODUCT  KLEIN        // <<< KLEIN, GROOT of SPREKER
#endif

// ---------- Alleen het deel van jouw product telt ----------
#if PRODUCT == KLEIN
#define MATRIX_MODULES   12   // <<< 1 strip van 4-in-1 = 4, 3 strips = 12

#elif PRODUCT == GROOT
#define MATRIX_MODULES   20   // <<< 1 ledprint = 5, 4 ledprints = 20
#define MATRIX_OMGEKEERD 0    // <<< 1 = beeld op zijn kop. Nodig in de 3D-geprinte voorkant

#elif PRODUCT == SPREKER
#define VOLUME           40   // <<< 0 tot en met 100, begin laag
#define VERSTERKER       2    // <<< 2 = versterker aan zolang het licht is, 1 = alleen bij een melding, 0 = altijd aan

#endif

// Meer nodig? Kijk in standaard.h en zet de regel die je wilt veranderen hieronder.
