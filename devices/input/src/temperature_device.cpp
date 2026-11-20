#include "temperature_device.h"
#include <chrono>
#include <cmath> // std::lround
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <thread>

static constexpr std::chrono::seconds SEND_INTERVAL(10); // send every 10 seconds

static constexpr std::chrono::milliseconds GYRO_POLL_INTERVAL(10);

TemperatureDevice::TemperatureDevice(const std::string &hubIp, int hubPort)
    : InputDevice(hubIp, hubPort, "TEMP"),
      sensor(SPI_DEV)
{
    if (sensor.openSPI() != 0 || !sensor.isOpen())
    {
        throw std::runtime_error("Failed to open SPI device " SPI_DEV);
    }

    // Reads the temperature registers until the gyroscope is in normal mode
    for (int attempt = 1; attempt <= 3; ++attempt)
    {
        if (sensor.writeReg(BMI160_CMD_REG, BMI160_CMD_GYRO_NORMAL) != 0)
        {
            throw std::runtime_error("Failed to write gyro start command");
        }

        for (int i = 0; i < 12; ++i) // waits up to 120 ms per attempt
        {
            std::this_thread::sleep_for(GYRO_POLL_INTERVAL);
            uint8_t status = 0;
            if (sensor.readReg(BMI160_PMU_STATUS_REG, 1, &status) != 0)
            {
                throw std::runtime_error("Failed to read PMU_STATUS");
            }
            uint8_t gyrStatus = (status >> 2) & 0x3; // gyro status bits
            if (gyrStatus == 0x1)                    // normal mode
            {
                return;
            }
        }
        std::cerr << "Gyro start attempt " << attempt << " failed, retrying" << std::endl;
    }
    throw std::runtime_error("Gyroscope did not enter normal mode");
}

void TemperatureDevice::run()
{
    std::cout << "Temperature device " << deviceId
              << " sending every " << SEND_INTERVAL.count() << "s" << std::endl;

    while (true)
    {
        int16_t raw = 0;
        if (sensor.readTemperature(raw) != 0)
        {
            throw std::runtime_error("Failed to read temperature");
        }

        // 0x8000 is not a valid temperature
        if (raw == INT16_MIN)
        {
            std::cerr << "Invalid temperature value, skipping" << std::endl;
        }
        else
        {
            // Converts the raw value to degrees C * 100
            int centiDegrees = static_cast<int>(std::lround((raw / 512.0 + 23.0) * 100.0));

            if (!sendToHub(static_cast<uint32_t>(centiDegrees)))
            {
                // Sends the next reading after 10 seconds
                std::cerr << "Failed to send temperature" << std::endl;
            }
            else
            {
                std::cout << "Sent temperature " << centiDegrees / 100.0 << " C" << std::endl;
            }
        }

        std::this_thread::sleep_for(SEND_INTERVAL);
    }
}
