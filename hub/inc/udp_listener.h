#ifndef UDP_LISTENER_H
#define UDP_LISTENER_H

#include "device_registry.h"
#include "server_connection.h"

#include <atomic>
#include <condition_variable>
#include <map>
#include <mutex>
#include <thread>

class UdpListener
{
  public:
    ~UdpListener();
    UdpListener(device_registry &device_registry, serverConnection &server);

    void sendToOutputDevices();
    // bool isHeaderValid(const MessageHeader& header);
    bool start();
    void stop();

  private:
    void run();

    device_registry &device_registry_;
    serverConnection &server_;

    std::atomic<bool> running_{false};
    bool send_ = false;

    int socket_fd_{-1};

    std::string currentInputId;
    uint32_t currentInputValue{0};
    std::map<std::string, uint32_t>
        lastSentValues_; // store last sent message to toggle light on/off when button is pressed multiple times

    std::thread send_worker_;
    std::thread worker_;
    std::mutex mtx;
    std::condition_variable cv;

    std::map<Output_device *, std::string> idToIp;
};

#endif // UDP_LISTENER_H