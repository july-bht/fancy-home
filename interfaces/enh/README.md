# ENH – Enhedsbeskeder (device → hub)

UDP-datagram fra enheder til hubben på `HUB_UDP_PORT` (8008).

Én besked = er 20 bytes:

| Bytes | Felt | Indhold |
| --- | --- | --- |
| 0–15 | `deviceId` | 15 tegn + `\0`, fx `BTN-a3B9x2YwQ1` |
| 16–19 | `value` | `uint32_t` i network byte order (big-endian) |


## Value

| Prefix | `value` |
| --- | --- |
| `BUTT` | `1` = trykket |
| `LGHT` | `1` = tændt, `0` = slukket |

