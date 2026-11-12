#include "temperature_device.h"
#include <chrono>
#include <cmath>        // std::lround
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <thread>

static constexpr std::chrono::seconds SEND_INTERVAL(30);

// Temperature is only valid while the gyroscope is in normal mode
// (datasheet 2.11.8). After starting it, wait for PMU_STATUS to confirm.
static constexpr int GYRO_START_POLLS = 25;   // up to 250 ms
static constexpr std::chrono::milliseconds GYRO_POLL_INTERVAL(10);

TemperatureSensorDevice::TemperatureSensorDevice(const std::string &hubIp, int hubPort)
    : InputDevice(hubIp, hubPort, "TEMP"),
      sensor(SPI_DEV)
{
    if (sensor.openSPI() != 0 || !sensor.isOpen())
    {
        throw std::runtime_error("Failed to open SPI device " SPI_DEV);
    }

    // Start the gyroscope 
    if (sensor.writeReg(BMI160_CMD_REG, BMI160_CMD_GYRO_NORMAL) != 0)
    {
        throw std::runtime_error("Failed to start gyroscope");
    }

    for (int i = 0; i < GYRO_START_POLLS; ++i)
    {
        std::this_thread::sleep_for(GYRO_POLL_INTERVAL);
        uint8_t status = 0;
        if (sensor.readReg(BMI160_PMU_STATUS_REG, 1, &status) != 0)
        {
            throw std::runtime_error("Failed to read PMU_STATUS");
        }
        uint8_t gyrStatus = (status >> 2) & 0x3; // gyr_pmu_status is bits [3:2]
        if (gyrStatus == 0x1) // 0b01 = normal mode
        {
            return;
        }
    }
    throw std::runtime_error("Gyroscope did not enter normal mode");
}

void TemperatureSensorDevice::run()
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

        // 0x8000 is invalid 
        if (raw == INT16_MIN)
        {
            std::cerr << "Invalid temperature word, skipping" << std::endl;
        }
        else
        {
            // degrees C = (raw / 2^9) + 23.
            // Sent as centi-degrees so the 4-byte value field stays an integer.
            // Rounded, so raw 0x7FFF = 8700 and raw 0x8001 = -4100.
            // Full 4-byte value examples:
            //   21.50 C -> 2150 -> 00 00 08 66
            //   23.00 C -> 2300 -> 00 00 08 FC
            //   87.00 C -> 8700 -> 00 00 21 FC
            //   -41.00 C -> -4100 -> FF FF EF FC (int32 wraparound)
            int centiDegrees = static_cast<int>(std::lround((raw / 512.0 + 23.0) * 100.0));

            if (!sendToHub(static_cast<uint32_t>(centiDegrees)))
            {
                // A lost UDP packet is not fatal - the next reading is 30s away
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
