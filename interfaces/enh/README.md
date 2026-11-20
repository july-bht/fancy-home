# ENH – Enhedsbeskeder (device <-> hub)

UDP-datagram fra enheder til hubben på `HUB_UDP_PORT` (8008).

Én besked er 20 bytes:

| Bytes | Felt | Indhold |
| --- | --- | --- |
| 0–15 | `deviceId` | 15 tegn + `\0`, fx `BTN-a3B9x2YwQ1` |
| 16–19 | `value` | `uint32_t` i network byte order |


## Value

| Prefix | Value | Bytes |
| --- | --- | --- |
| `BUTT` | `1` = trykket | `00 00 00 01` |
| `LGHT` | `1` = tændt, `0` = slukket | `00 00 00 01` / `00 00 00 00` |
| `TEMP` | temperatur i °C × 100 (`2150` = 21,50 °C & `-4200` = -42,00 °C). | `00 00 08 66` / `FF FF EF 98` |
| `DISP` | skærmen viser value som et tal, præcis som modtaget (`2150` viser `2150`); `0xFFFFFFFF` = ryd skærmen | `00 00 08 66` / `FF FF FF FF` |
