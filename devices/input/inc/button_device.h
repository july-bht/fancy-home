#ifndef BUTTON_DEVICE_H
#define BUTTON_DEVICE_H

#include "input_device.h"
#include "button.h"

// Sends a message to the hub each time the button is pressed
class ButtonDevice : public InputDevice
{
public:
    ButtonDevice(const std::string &hubIp, int hubPort);

    void run() override;

private:
    Button button;
};

#endif // BUTTON_DEVICE_H