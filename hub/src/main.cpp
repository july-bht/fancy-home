#include "../inc/server_connection.h"
#include "../inc/preferences.h"
#include <iostream>


int main() {
    std::cout << "Starting" << std::endl;

    serverConnection sC{};
    PreferenceManager prefManager{};

    sC.listen();

    if (sC.getPreferenceReceived()) { 

        prefManager.updatePref(sC.getPrefBuffer());

        sC.setPreferenceReceived(false);
    }


    return 0;
}