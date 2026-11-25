#include "../inc/hub_connection.h"

int ConnectedHubs::getHubSocket(const std::string& hubID) const {
    for (const auto& hub : hubs) {
        if (hub.hubID == hubID) {
            return hub.socket;
        }
    }
    return -1; // Return -1 if the hubID is not found
}

void ConnectedHubs::addHub(int socket, const std::string& hubID) {
    // Check if the hubID already exists
    for (const auto& hub : hubs) {
        if (hub.hubID == hubID) {
            return; // Hub ID already exists, do not add it again
        }
    }
    // Add the new hub connection
    hubs.push_back({socket, hubID});
}