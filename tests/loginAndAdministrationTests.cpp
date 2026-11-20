//
// Created by emilo on 08/11/2026.
//
#include "database.h"
#include <iostream>
#include <string>


int main() {
    Database db;
    if (db.init()) {
        std::cout << "Database initialized" << std::endl;

            // [ ADDING FUNCTIONS TEST ] Overall status: Works!
        // [ GETTING FUNCTIONS TEST ] Overall status: Not started yet!
        // TODO write getting functions here!
        // test get hub by id 1

        std::cout << "=== GET TESTS FROM DATABASE === \n\n";


        std::cout << "\n\nTEST FETCH FOR ADMIN BY HOME ID 1!\n";
        Database::admin admin1 {};
        if (db.fetchAdmin(1, admin1)) { // home id = 1
            std::cout << "Admin ID: " << admin1.home_id << "\nUsername: " << admin1.username << "\nPassword: " << admin1.password << "\nCorresponding home id: " << admin1.home_id << std::endl;
        }
        else {
            std::cout << "admin for home 1 not found" << std::endl;
        }

        std::cout << "\n\n========= TEST LOGIN FOR DjSwaxy BY password ILoveMyDog1234 and HOME ID 1! ========= \n";

        if (db.login("DjSwaxy", "ILoveMyDog1234", 1)) {
            std::cout << "\n\n Login for DjSwaxy successful" << std::endl;
        }
        else {
            std::cout << "\n\nLogin for DjSwaxy failed" << std::endl;
        }
        std::cout << "\n========= Now trying with a wrong username ========= \n";
        if (db.login("djmeow", "ILoveMyDog1234", 1)) {
            std::cout << "\n\n Login for djmeow successful" << std::endl;
        }
        else {
            std::cout << "\n\nLogin for djmeow failed" << std::endl;
        }


        std::cout << "\n\n== All tests done ==" << std::endl;
        db.close();
        return 0;
    }


}
