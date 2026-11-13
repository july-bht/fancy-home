# IO devices

All Raspberry Pi device programs live here. Every device is one child class of
`InputDevice` or `OutputDevice` plus one small hardware driver class.

## Class diagram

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

    ButtonDevice *-- Button : reads
    TemperatureDevice *-- BMI160 : reads
    LightDevice *-- Light : controls
    DisplayDevice *-- Display : controls
    Button *-- GpioLine
    Light *-- GpioLine
```

- `Device` owns the UDP connection to the hub, the device ID and the
  send/receive functions. All messages are 20 bytes: 16-byte device ID +
  4-byte value (big-endian). See `interfaces/enh/README.md`.
- Hardware drivers (`Button`, `Light`, `BMI160`, `Display`) know nothing
  about the network. They are owned by (composed into) the device class,
  never inherited.
- New devices follow the existing ones: extend `InputDevice` or
  `OutputDevice`, compose the hardware driver, implement `run()`.
