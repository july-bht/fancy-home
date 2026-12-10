
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include "../hub/inc/device.h"
#include "../hub/inc/udp_listener.h"
#include "../hub/inc/device_registry.h"
#include "../interfaces/enh/inc/device_message.h"
#include <iostream>
#include <cstring>
#include <thread>
#include <chrono>
// compile kommand
//g++ hub/src/device.cpp hub/src/device_registry.cpp hub/src/udp_listener.cpp interfaces/enh/src/device_message.cpp tests/test_udplistener_udp_IO.cpp -o test_udplistener_IO

constexpr int PORT = 8008;

void test(UdpListener& udp) {

    udp.start();

}


int main() {
    device_registry registry{};
    UdpListener udp{registry};

     char id_i[16] = "BUTN-1000000000"; //syntax gør at \0 sættes til sidst [16]
     char id_o_one[16] = "LGHT-1000000000";
     char id_o_two[16] = "LGHT-2000000000";
     char id_o_three[16] = "LGHT-3000000000";

    // Hub only information - hub knows these devices thorugh UDP with IO
    Input_device  *i_one = registry.addInputDevice(id_i);
    Output_device *o_one = registry.addOutputDevice(id_o_one);
    Output_device *o_two = registry.addOutputDevice(id_o_two);
    registry.addOutputDevice(id_o_three);

    std::vector<std::string> o_ids{id_o_one, id_o_two};

    i_one->addPref(*o_one);
    i_one->addPref(*o_two);

    registry.getOutputDeviceById(o_one->getId())->addPref(5, 0.2);

    
    IOmessage output_test;
    std::memcpy(output_test.deviceID, id_o_one, sizeof(output_test.deviceID));
    output_test.value = 1;
    std::vector<char> payloadVector_on_one = toVector(output_test); 
   
    
    IOmessage input_test;
    std::memcpy(input_test.deviceID, id_i, sizeof(input_test.deviceID));
    input_test.value = 1;
    std::vector<char> payloadVector_in = toVector(input_test); 

    std::thread worker(test, std::ref(udp));

    std::this_thread::sleep_for(std::chrono::seconds(5));
    udp.stop();
    return 0;
   
    
}