#ifndef I2C_DRIVER_HPP
#define I2C_DRIVER_HPP

#include "com_interface.hpp"

// I2C bus driver for /dev/i2c-1, used by the SSD1306 OLED library
class I2CDriver : public SYSHAT::ICommInterface {
public:
  I2CDriver();
  ~I2CDriver();

  int8_t write(uint8_t slaveAddress, const uint8_t *buf,
                uint16_t length) override;

  int8_t read(uint8_t slaveAddress, uint8_t *buf, uint16_t length) override;

  bool isOpen() const { return fd_ >= 0; }

private:
  int fd_ = -1;
};

#endif // I2C_DRIVER_HPP