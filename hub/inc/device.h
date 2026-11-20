#include <vector>
#include <string>
#pragma once

class device {
    public:
        device(std::string id);
        std::string getId();
    private:
        std::string id_;
};

class output_device : public device {
     struct preferences {
        //preferences() = default;
        int activationTime;
        double value; // procent of usage, e.g., 0.7 -> 70% light intensity for a light sensor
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
