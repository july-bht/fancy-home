#pragma once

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
