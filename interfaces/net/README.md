
## Beskedformat 

Dette dokument beskriver formattet for beskeder, der sendes over TCP mellem hub og server.

### Protokol og Framing
Vi benytter binaere C++ structs til at overfoere data. Fordi TCP er en datastroem og ikke kender forskel paa indviduelle beskeder, benytter vi en *fast header* i stedet for et newline-tegn til at adskille dem. Modtageren laeser foerst headeren (de foerste 8 bytes) for at aflaese `payload_size`. Derefter ved modtageren praecis, hvor mange indkommende bytes der skal laeses i bufferen, foer hele beskeden er modtaget og memory-castes til den korrekte struct.

### Struktur (Header og Payload)
For at holde formatet ens og goere det nemt at haandtere i C++ hukommelsen, deles beskeden op i en generel `Header` og en specifik `Payload`.

Et standard besked-objekt har altid foelgende struktur:
- `command` (enum): Identificerer typen af besked (action/event).
- `payload_size` (int): Fortaeller hvor meget data der foelger efter headeren.

### Generel Skabelon paa C++ Struct
```cpp
// Enum for Identifying the type of message
enum class CommandType : uint32_t {
    BUTTON_EVENT = 1,
    SET_PREFERENCES = 2
};

// The fixed header that always get send as the first
struct MessageHeader {
    CommandType command;
    uint32_t payload_size; // The size of the specific payload in bytes
};
```

### Eksempler paa beskeder
Naar hubben registrerer et knaptryk, sendes headeren med command sat til `BUTTON_EVENT` og `payload_size` sat til `sizeof(ButtonEventPayload)`, hvorefter foelgende struct sendes over netvaerket:

#### Fra hub til server - Knaptryk
```cpp
struct ButtonEventPayload {
    char device_id[16];   // fx. "pi_hub_01"
    uint8_t action;       // fx. 1 for toggle
    uint8_t light_state;  // fx. 1 for on, 0 for off
};
```

#### Fra server til hub - praeferencer
Naar serveren sender nye indstillinger til hubben, benyttes `SET_PREFERENCES` i headeren, efterfulgt af denne struct som payload:

```cpp
struct SetPreferencesPayload {
    uint32_t auto_turn_off_seconds; // fx. 60
    uint8_t default_brightness;     // fx. 85 (0-100%)
};
```
