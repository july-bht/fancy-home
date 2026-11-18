//
// Created by emilo on 08/11/2026.
//
#include "database.h"
#include <iostream>
#include <string>


int main() {
    Database db;
    if (db.opendatabase("../TestingDatabase.db")) {
        std::cout << "Database initialized" << std::endl;

            // [ ADDING FUNCTIONS TEST ] Overall status: Works!
        // [ GETTING FUNCTIONS TEST ] Overall status: Not started yet!
        // TODO write getting functions here!
        // test get hub by id 1

        std::cout << "=== GET TESTS FROM DATABASE === \n\n";


        std::cout << "\n\nTEST FETCH FOR ADMIN BY USERNAME DJSWAXY and CORRECT PASSWORD\n";
        Database::admin admin1 {};
        if (db.fetchAdmin("DjSwaxy", admin1)) { // home id = 1
            std::cout << "Admin ID: " << admin1.admin_id << "\nUsername: " << admin1.username << "\nPassword: " << admin1.password << "\nCorresponding home id: " << admin1.home_id << std::endl;
        }
        else {
            std::cout << "admin with selected username not found" << std::endl;
        }

        std::cout << "\n\nTEST FETCH FOR ADMIN BY USERNAME POOKNUCKLE and CORRECT PASSWORD\n";
        Database::admin admin2 {};
        if (db.fetchAdmin("Pooknuckle", admin2)) { // home id = 1
            std::cout << "Admin ID: " << admin2.admin_id << "\nUsername: " << admin2.username << "\nPassword: " << admin2.password << "\nCorresponding home id: " << admin2.home_id << std::endl;
        }
        else {
            std::cout << "admin with selected username not found" << std::endl;
        }

        std::cout << "\n\n========= TEST LOGIN FOR DjSwaxy BY password ILoveMyDog1234 ========= \n";

        std::cout << "Trying to login to djswaxy with ilovemydog password. Home for djswaxy admin:\n" << db.login("DjSwaxy", "ILoveMyDog1234");


        std::cout << "\n========= Now trying with a wrong username ========= \n";
        std::cout << "Trying to login to Swaxa with ilovemydog password. Home for swaxa admin:\n" << db.login("Swaxa", "ILoveMyDog1234");



        std::cout << "\n\n== All tests done ==" << std::endl;
        db.close();
        return 0;
    }


}
