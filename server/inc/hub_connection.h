#ifndef SERVER_HUB_CONNECTION_H
#define SERVER_HUB_CONNECTION_H

#include <string>
#include <vector>

struct HubConnection {
    int socket;
    int hubID;
};

struct ConnectedHubs {
    std::vector<HubConnection> hubs;

    int getHubSocket(const int hubID) const;
    void addHub(int socket, const int hubID);

    // Returns false if the hub is not connected, or an id is too long for the message.
    bool sendPreference(int hubID, const std::string &input, const std::vector<std::string> &outputs);

};

#endif //SERVER_HUB_CONNECTION_H