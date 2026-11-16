#pragma once

#include "input_device.h"
#include "button.h"

// input device sends button press events to the hub
class ButtonDevice : public InputDevice
{
public:
    ButtonDevice(const std::string &hubIp, int hubPort);

    void run() override;

private:
    Button button;
};
