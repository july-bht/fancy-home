#pragma once

#include <atomic>
#include <thread>

class UdpListener
{
public:
    ~UdpListener();

    bool start();
    void stop();

private:
    void run();

    int socket_fd_{-1};
    std::atomic<bool> running_{false};
    std::thread worker_;
};