//
// Created by djswaxy on 03.11.2026.
//
#include <string>
#include <sqlite3.h>
#include <vector>
#ifndef DATABASE_TESTING_DATABASE_H
#define DATABASE_TESTING_DATABASE_H


class Database {

private: // DO NOT TOUCH OR YOU WILL BREAK SOMETHING
    std::string DatabasePath = "../"; // TOUCH THIS!!! CHANGE TO ANOTHER DATABASE PATH IF YOU WANT
    std::string DatabaseName = "TestingDatabase"; // CHANGE IF YOU WANT TO CHANGE THE NAME OF THE DATABASE
    sqlite3* DB;



public:
    struct hub {
        int hub_id;
        std::string hub_name;
        int home_id;
    };
    struct preference {
        int pref_id;
        std::string input_id;
        std::string output_id;
        std::string timestamp;
    };
    struct device {
        std::string device_id;
        std::string type;
        int hub_id;
        std::string device_name;
    };
    struct admin {
        int admin_id;
        std::string username;
        std::string password;
        int home_id;
    };
    struct Reading {
        std::string device_id;
        double value;
        std::string timestamp;
    };
    // needs to be public for main functions to access
    // CRITICAL CORE FUNCTIONS --- DO NOT EDIT WITHOUT EXPLICITLY TALKING TO EMIL FIRST!
    bool execute_SQL(std::string sqlcommand);
    bool init();
    void close();
    // CRITICAL CORE FUNCTIONS --- DO NOT EDIT WITHOUT EXPLICITLY TALKING TO EMIL FIRST!


    // regular add/append/update functions
    // all functions including timestamp may be changed so its auto added, left currently for manual control :P
    bool addHome(std::string homename);
    bool addAdmin(std::string username, std::string password, int home_id);
    bool addHub(std::string hub_name, int home_id);
    bool addDevice(std::string device_id, std::string type, int hub_id, std::string device_name);
    bool appendReading(std::string device_id, float value, std::string timestamp); // maybe change value type to float or int or something...
    bool appendPreference(std::string input_id, std::string output_id, std::string timestamp); // add NEW preference
    bool deletePreference(int pref_id);

    // div helper functions:
    std::string getTimestampNow();
    // TODO: getting functions
    bool fetchHubByID(int hub_id, hub& hub); // lookup hub 1
    bool fetchPreferencesByHub(int hub_id, std::vector<preference>& out);
    bool fetchPreferencesByHome(int hub_id, std::vector<preference>& out);
    bool fetchPreferencesByInput(std::string input_id, std::vector<preference>& out);
    bool fetchDevicesByHomeID(int home_id, std::vector<device>& out);
    bool fetchAdmin(std::string username, admin& admins);
    int login(std::string username, std::string password);
    int getHubIDbyHomeID(int home_id);
    std::string getHomeName(int home_id);

    bool getReadingsByHome(int home_id, std::vector<Reading>& out);






};

#endif //DATABASE_TESTING_DATABASE_H
