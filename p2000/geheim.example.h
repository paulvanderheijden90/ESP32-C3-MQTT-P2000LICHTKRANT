// Wifi en logins van 1 bordje. Kopieer dit bestand naar geheim.h en vul het in.
// geheim.h staat in .gitignore en komt dus nooit in deze openbare repo.
// Bewaar hem in je eigen prive-repo, in een map met de naam van het bordje.
#pragma once

#define WIFI_SSID     "JOUW_WIFI"               // <<< NAAM VAN DE WIFI (2,4 GHz)
#define WIFI_PASSWORD "JOUW_WACHTWOORD"         // <<< HIER HET WIFI-WACHTWOORD

#define APPARAAT      "esp_p2000_thuis"       // <<< EIGEN naam per bordje: letters, cijfers en streepjes (_ of -), hoogstens 30

#define MQTT_HOST     "ADRES_VAN_DE_BROKER"     // <<< ADRES BIJ EMQX, leeg ("") = MQTT uit
#define MQTT_USER     "JOUW_EMQX_LOGIN"         // <<< HIER DE EMQX-LOGIN, let op hoofdletters
#define MQTT_PASS     "WACHTWOORD_VAN_DE_ESP"   // <<< HIER HET WACHTWOORD VAN DIE LOGIN

// Lichtkrant: zelfde als in NTFY_URL van de ontvanger op de Pi.
// Spreker:    zelfde als in NTFY_URL van het spraakprogramma op de Pi. Dat is een ANDER kanaal.
#define NTFY_TOPIC    "JOUW_NTFY_KANAAL"        // <<< NAAM VAN HET NTFY-KANAAL
