#include "../hub/inc/device.h"
#include "../hub/inc/device_registry.h"
#include <iostream>
#include <cstring>
int main() {

    device_registry registry{};

    // Example id recieved from server
    char button_id[16] = "button-0001\0\0\0\0";
    char light_one_id[16] = "light-0001\0\0\0\0\0";

    // Creating new devices 
    input_device button_one{button_id};
    input_device button_two{"button-0002"};
    output_device light_one{light_one_id};
    output_device light_two{"light-0002"};

    // Adding devices to registry
    registry.addInputDevice(&button_one);
    registry.addInputDevice(&button_two);
    registry.addOutputDevice(&light_one);
    registry.addOutputDevice(&light_two);

    // Testing getId() 
    std::cout << "\n";
    std::cout << "testing getId()" << "\n";
    std::cout << "button one id: " << button_one.getId() << std::endl;
    std::cout << "light one one id: " << light_one.getId() << std::endl;

    char light_one_id_back[16];

    // Converting id back to char array
    strcpy(light_one_id_back, light_one.getId().c_str());
    std::cout << "light one recreated char array: " << light_one_id_back << "\n\n";
    
    // Binding input device to output device: button_one --> light_one, light_two
    button_one.addPref(light_one);
    button_one.addPref(light_two);

    // Add activationTime and value preferences to output devices
    light_one.addPref(5, 0.5);
    light_two.addPref(3, 0.7);

    // Testing output device preferences from output device and from inputdevice --> outputdevice --> prefernces
    int activationT = light_two.getPref().activationTime;
    int activationT_two = button_one.getPref().output_devices[1]->getPref().activationTime;

    std::cout << "Testing getPref() \n";
    std::cout << "light_two --> pref --> activationTime: " << activationT << "\n";
    std::cout << "button_one --> light_two --> pref --> activationTime: " << activationT_two << "\n\n";

    std::cout << "inputdevices --> outputdevices --> preferences " << std::endl;
    auto output = button_one.getPref().output_devices; 
    for (int i = 0; i <= output.size()-1; i++) {  
        auto outputPref = output[i]->getPref();    
        std::cout << "Id: " << output[i]->getId() << std::endl;
        std::cout << "Activation time: " << outputPref.activationTime << std::endl;
        std::cout << "Value: " << outputPref.value << std::endl;
    }
    std::cout << "\n";
    std::cout << "Testing listAllDevices()" << "\n\n";
    registry.listAllDevices();

    std::cout << "Testing get getOutputDeviceById() \n"; 
    std::cout << "Get getOutputDeviceById() --> getPref() --> activationTime \n";
    auto test = registry.getOutputDeviceById("light-0002")->getPref().activationTime;
    std::cout << "activation time:" << test << "\n\n";

    std::cout << "Testing addPref()\n";
    
    std::cout << "Inputdevice --> output_device[1] --> addPref(12, 0.8) --> activationTime \n";
    button_one.getPref().output_devices[1]->addPref(12, 0.8);

    test = registry.getOutputDeviceById("light-0002")->getPref().activationTime;
    std::cout << "new activation time: " <<  test << "\n";

    std::cout << "output_devide[1] --> addPref(10, 0.8) --> activationTime \n";
    registry.getOutputDeviceById("light-0002")->addPref(10,0.8);

    test = button_one.getPref().output_devices[1]->getPref().activationTime;

    std::cout << "new activation time: " << test << std::endl;

    
    std::cout << "Testing not valid getInputDeviceById() input \n";
    std::cout << registry.getInputDeviceById("not-valid-id") << "\n";

    return 0;

}
