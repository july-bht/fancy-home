#ifndef UDP_LISTENER_H
#define UDP_LISTENER_H

#include <atomic>
#include <thread>
#include "device_registry.h"
#include <map>
#include <mutex>
#include <condition_variable>




class UdpListener
{
public:
    ~UdpListener();
    explicit UdpListener(device_registry &device_registry);

    void sendToOutputDevices();
    //bool isHeaderValid(const MessageHeader& header);
    bool start();
    void stop();

    

private:
    void run();

    device_registry &device_registry_;

    std::atomic<bool> running_{false};
    bool send_ = false;

    int socket_fd_{-1};

    std::string currentInputId;

    std::thread send_worker_;
    std::thread worker_;
    std::mutex mtx;
    std::condition_variable cv;

     std::map<Output_device*, std::string> idToIp;
};

#endif // UDP_LISTENER_H