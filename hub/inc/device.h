#ifndef DEVICE_H
#define DEVICE_H

#include <vector>
#include <string>


// The device class represents a generic device with an ID. It serves as a base class for input and output devices.
class device {
    public:
        device(std::string id);
        std::string getId();
    private:
        std::string id_;
};

// The output_device class represents an output device, which inherits from the device class. It has preferences for activation time and value.
class output_device : public device {
     struct preferences {
        int activationTime{};
        double value{}; // procent of usage, e.g., 0.7 -> 70% light intensity for a light sensor
        std::string timestamp;
    };

    public:
        output_device();
        output_device(std::string id);
        void addPref(int aT, double val);
        preferences getPref();
        
    private:
        preferences pref_;
};

// The input_device class represents an input device, which inherits from the device class. It has preferences for associated output devices.
class input_device : public device {
    struct preferences {
            std::vector<output_device*> output_devices;
            std::string timestamp;
    };
    public:
        input_device();
        input_device(std::string id);
        void addPref(output_device& outDev);
        preferences getPref();
    private:
        preferences pref_;
};

#endif
