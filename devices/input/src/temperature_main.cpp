#include <iostream>
#include <string>
#include "temperature_device.h"
#include "device_config.h"

int main(int argc, char *argv[])
{
    // The hub IP can be given as the first argument
    std::string hubIp = (argc > 1) ? argv[1] : config::HUB_IP;

    try
    {
        TemperatureDevice device(hubIp, config::HUB_UDP_PORT);
        device.run(); // never returns on success
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
