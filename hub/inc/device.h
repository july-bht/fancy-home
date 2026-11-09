#include <string>

class Device
{

public:
    Device(int id, std::string name, int at, int val);
    virtual void setValue(int newValue); // light sensitivity, brightness etc..
private:
    int device_id;
    std::string device_name;
    int activationTime;
    int value;
};

// 


/*
struct Device
{
    int device_id;
    std::string device_name;
};
*/