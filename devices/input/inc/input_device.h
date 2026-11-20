#ifndef INPUT_DEVICE_H
#define INPUT_DEVICE_H

#include "device.h"

// Input devices read hardware and send values to the hub
class InputDevice : public Device
{
public:
    using Device::Device; // Inherit constructors from Device
};

#endif // INPUT_DEVICE_H