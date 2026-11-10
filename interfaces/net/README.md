
## Beskedformat 

Dette dokument beskriver formattet for beskeder, der sendes over TCP mellem hub og server.

### Protokol og Framing
Vi benytter binaere C++ structs til at overfoere data. Frem for at bruge en dynamisk header og forskellig payload size, pakkes hele beskeden nu ind i en enkelt samlet `Message` struct, som overfoeres over netvaerket. Fordi `Message` benytter en `std::variant` til sin data, vil structen have en fast allokeret stoerrelse baseret paa den stoerste af de mulige payloads.

### Struktur (Command og Payload)
For at holde formatet ens og goere det nemt at haandtere direkte i C++ hukommelsen, deles beskeden op i en overordnet `Message`, der indeholder en kommando og selve dataen.

Et standard besked-objekt har altid foelgende struktur:
- `command` (enum): Identificerer typen af besked som en `uint8_t`.

- `payload` (`std::variant`): Et alias kaldet `Payload`, der indeholder den specifikke indlejrede data.

### Generel Skabelon paa C++ Struct
```cpp
// Enum to identify the type of message
enum class CommandType : uint8_t {
    // Hub to server
    INPUT_EVENT = 1,
    OUTPUT_EVENT = 2,

    // Server to Hub
    SET_PREFERENCES = 11
};

// The fixed message-struct that get sent
struct MessageHeader {
    CommandType command;
    uint32_t payload_size;
};
```

### Eksempler paa beskeder
Naar der sendes en besked, benyttes en af de understoettede structs som `Payload` i vores `Message` struct.

#### Fra hub til server - Knaptryk
Naar hubben registrerer et event (f.eks. fra en knap), sendes `Message` med `command` sat til `INPUT_EVENT`, og foelgende struct benyttes i payloaden:
```cpp
struct EventPayload {
    char device_id[16]; // Identification of the device
    uint8_t action; // fx. 1 for press, 0 for release
};
```
