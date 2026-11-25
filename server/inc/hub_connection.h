#ifndef SERVER_HUB_CONNECTION_H
#define SERVER_HUB_CONNECTION_H

#include <string>
#include <vector>

struct HubConnection {
    int socket;
    std::string hubID;
};

struct ConnectedHubs {
    std::vector<HubConnection> hubs;

    int getHubSocket(const std::string& hubID) const;
    void addHub(int socket, const std::string& hubID);
};

#endif //SERVER_HUB_CONNECTION_H