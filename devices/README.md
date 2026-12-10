# IO-enheder

Alle Raspberry Pi device-programmer ligger her. Hver enhed er én child-klasse
af `InputDevice` eller `OutputDevice` plus én lille hardware-driver-klasse.

- `Device` ejer UDP-forbindelsen til hubben, device-ID'et og
  send/receive-funktionerne. Alle beskeder er 20 bytes: 16-byte device-ID +
  4-byte value (big-endian). Se `interfaces/enh/README.md`.
- Hardware-driverne (`Button`, `Light`, `BMI160`, `Display`) ved ingenting om
  netværket. De ejes af (komponeres ind i) device-klassen, aldrig nedarvet.
- Nye enheder følger de eksisterende: extend `InputDevice` eller
  `OutputDevice`, komponér hardware-driveren, implementér `run()`.
