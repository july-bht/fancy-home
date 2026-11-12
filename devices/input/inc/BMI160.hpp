#ifndef BMI160_HPP
#define BMI160_HPP

#include <cstdint>
#include <linux/spi/spidev.h>

#define BMI160_CHIP_ID_REG 0x00
#define BMI160_TEMP_REG 0x20 // temperature LSB (0x21 is MSB)
#define BMI160_PMU_STATUS_REG 0x03 // acc bits [5:4], gyr bits [3:2], mag bits [1:0]
#define BMI160_CMD_REG 0x7E
#define BMI160_CMD_GYRO_NORMAL 0x15 // starts the gyroscope, required for valid temperature
#define BMI160_REG_DUMMY 0x7F // dummy read needed once after opening SPI (datasheet 3.2.1)

#define SPI_SPEED 1000000   // SPI clock frequency
#define SPI_BITS_PER_WORD 8 // Number of bits in one SPI dataframe

#define MAXBUFSIZE 32 // Max. TX/RX buffer size in bytes

// SPI device file descriptor
#define SPI_DEV "/dev/spidev0.0"

class BMI160
{
private:
  int fd = -1;
  const char *device;
  struct spi_ioc_transfer tx[1];
  uint8_t buffer[MAXBUFSIZE] = {};

public:
  BMI160(const char *spiDevice = SPI_DEV);
  ~BMI160(void);
  bool isOpen(void) const;
  int openSPI(void);
  int closeSPI(void);
  int readReg(uint8_t reg, uint8_t nbytes);
  int readReg(uint8_t reg, uint8_t nbytes, uint8_t *outData);
  int writeReg(uint8_t reg, uint8_t data);

  // Reads the 16-bit temperature word into raw (two's complement, LSB first).
  // Note: only valid while the gyroscope is in normal mode (see datasheet 2.11.8).
  // Returns 0 on success, -1 on error.
  int readTemperature(int16_t &raw);
};

#endif
