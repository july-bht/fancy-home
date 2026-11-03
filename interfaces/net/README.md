--------------------
Beskedformat 
--------------------

Dette dokument beskriver formattet for beskeder, der sendes over TCP mellem hub og server

## Protokol og Framing
Vi benytter JSON-formaterede strenge til at overfoere data, fordi TCP er datastroem og ikke kender forskel paa indviduelle beskeder, bruger vi et newline-tegn (`\n`) for at markere slutningen paa en besked. Modtageren laeser indkommende bytes i en buffer, indtil `\n` moedes, hvorefter hele JSON-strengen parses.

## Struktur (KOMMANDO:DATA)
For at holde formatet standardiseret og goere det nemt at haandtere i C++, placeres "KOMMANDO" og "DATA" direkte som felter i JSON-objektet.

Et standard besked-objekt har altid foelgende struktur:
* `command` (string): Identificerer typen af besked (action/event).
* `data` (object): Et indlejret JSON-objekt, der indeholder de specifikke parametre (payload).

### Generel Skabelon paa JSON-fil
```json
{
  "command": "NAVN_PAA_KOMMANDO",
  "data": {
    "key": "value"
  }
}
```
---------
Eksempler paa beskeder
---------

### Fra hub til server - Knaptryk
```json
{
  "command": "BUTTON_EVENT",
  "data": {
    "device_id": "pi_hub_01",
    "action": "toggle",
    "light_state": "on"
  }
}
```

### Fra server til hub - praeferencer
```json
{
  "command": "SET_PREFERENCES",
  "data": {
    "auto_turn_off_seconds": 60,
    "default_brightness": 85
  }
}
```

Ved at bygge kommandoen direkte ind i JSON-objektet som en noegle frem for at have et praefiks foran filen, undgaar I at skulle lave manuel streng-filtrering, foer jeres C++ parser tager over.