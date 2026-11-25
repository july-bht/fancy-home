#ifndef SERVER_HUB_CONNECTION_H
#define SERVER_HUB_CONNECTION_H

#include <string>
#include <vector>
#include <mutex> // Only one thread may use the list at a time

struct HubConnection {
    int socket;
    int hubID;
};

struct ConnectedHubs {
    std::vector<HubConnection> hubs;
    std::mutex mutex; // Only one thread may use the list at a time

    int getHubSocket(const int hubID) const;
    void addHub(int socket, const int hubID);
    void removeHub(int socket);


    // Returns false if the hub is not connected, or an id is too long for the message.
    bool sendPreference(int hubID, const std::string &input, const std::vector<std::string> &outputs);

};

#endif //SERVER_HUB_CONNECTION_H