#ifndef DEVICE_REGISTRY_H
#define DEVICE_REGISTRY_H

#include "device.h"
#include <memory>
#include <string>
#include <vector>

class device_registry {
public:
  // Changed the addInputDevice and addOutputDevice methods to take a string ID instead of a pointer to a device.
  Input_device  *addInputDevice(const std::string &id);
  Output_device *addOutputDevice(const std::string &id);

  Output_device *getOutputDeviceById(std::string id);
  Input_device *getInputDeviceById(std::string id);
  void listAllDevices();

private:
  // changed the vectors to hold unique_ptrs to manage memory automatically
  std::vector<std::unique_ptr<Input_device>> input_devices_;
  std::vector<std::unique_ptr<Output_device>> output_devices_;
};

#endif