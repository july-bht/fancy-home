#include "device.h"
#include <string>
#include <vector>
class device_registry
{
public:
    void addDevice(int id, std::string name, int at, int val); //ind id, std::string device_name etc...
    void deleteDevice(Device device);
    Device getDevice(std::string name);
    std::string listAllDevices();

private:
    std::vector<Device> devices_;
};