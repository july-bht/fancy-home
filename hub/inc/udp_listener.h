#ifndef UDP_LISTENER_H
#define UDP_LISTENER_H

#include <atomic>
#include <thread>
#include "device_registry.h"

class UdpListener
{
public:
    ~UdpListener();
    explicit UdpListener(device_registry &device_registry);

    bool start();
    void stop();

private:
    void run();

    device_registry &device_registry_;

    int socket_fd_{-1};
    std::atomic<bool> running_{false};
    std::thread worker_;
};

#endif // UDP_LISTENER_H