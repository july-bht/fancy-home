#include "../inc/server_connection.h"
#include "../inc/preferences.h"

#include <iostream>


int main() {
    std::cout << "Starting" << std::endl;
    
    serverConnection sC{};
    sC.listen();
    return 0;
}