# IO-enheder

Alle Raspberry Pi device-programmer ligger her. Hver enhed er én child-klasse
af `InputDevice` eller `OutputDevice` plus én lille hardware-driver-klasse.

## Klasse-diagram

```mermaid
classDiagram
    direction TB

    class Device {
        <<abstract>>
        +Device(hubIp, hubPort, idPrefix)
        +run()* void
        #sendToHub(value uint32_t) bool
        #receiveFromHub(value uint32_t) bool
        #bindPort(port int) bool
        #deviceId string
    }

    class InputDevice {
        <<abstract>>
    }

    class OutputDevice {
        <<abstract>>
        +Device(hubIp, hubPort, idPrefix, listenPort)
    }

    Device <|-- InputDevice
    Device <|-- OutputDevice
    InputDevice <|-- ButtonDevice
    InputDevice <|-- TemperatureDevice
    OutputDevice <|-- LightDevice
    OutputDevice <|-- DisplayDevice

    class ButtonDevice {
        -button Button
        +run() void
    }
    class TemperatureDevice {
        -sensor BMI160
        +run() void
    }
    class LightDevice {
        -light Light
        +run() void
    }
    class DisplayDevice {
        -display Display
        +run() void
    }

    class Button {
        -line GpioLine
        +pollPress() int
    }
    class Light {
        -line GpioLine
        +turnOn() bool
        +turnOff() bool
    }
    class BMI160 {
        +readTemperature(raw int16_t) int
    }
    class Display {
        +clear() void
        +showValue(value uint32_t) void
    }
    class GpioLine {
        +read() int
        +write(value int) bool
    }

    ButtonDevice *-- Button : læser
    TemperatureDevice *-- BMI160 : læser
    LightDevice *-- Light : styrer
    DisplayDevice *-- Display : styrer
    Button *-- GpioLine
    Light *-- GpioLine
```

- `Device` ejer UDP-forbindelsen til hubben, device-ID'et og
  send/receive-funktionerne. Alle beskeder er 20 bytes: 16-byte device-ID +
  4-byte value (big-endian). Se `interfaces/enh/README.md`.
- Hardware-driverne (`Button`, `Light`, `BMI160`, `Display`) ved ingenting om
  netværket. De ejes af (komponeres ind i) device-klassen, aldrig nedarvet.
- Nye enheder følger de eksisterende: extend `InputDevice` eller
  `OutputDevice`, komponér hardware-driveren, implementér `run()`.
