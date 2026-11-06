#ifndef SERVER_CONNECTION_H
#define SERVER_CONNECTION_H
#include <iostream>
#include <cstdint>
#include <string>


class serverConnection {
    private:
        bool preferenceReceived = false;
        preferencePayload prefBuffer;

    public:
        //Constructor 
        serverConnection();

        // Checking if prefrences af received 
        bool getPreferenceReceived();
        void setPreferenceReceived(bool received);
        void setPrefBuffer(preferencePayload pref);
        preferencePayload getPrefBuffer();

        void listen(const Message& msg);
}


#endif