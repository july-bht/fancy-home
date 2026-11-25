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
};

#endif //SERVER_HUB_CONNECTION_H