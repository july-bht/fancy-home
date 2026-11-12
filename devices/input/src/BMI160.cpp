#include "BMI160.hpp"
#include <cstdint>
#include <cstring>
#include <fcntl.h>
#include <linux/spi/spidev.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <iostream>

// Constructor
BMI160::BMI160(const char* spiDevice) {
  device = spiDevice;

  memset(&tx,0,sizeof(tx));
  memset(&buffer,0,sizeof(buffer));
}

// Destructor
BMI160::~BMI160(void) {
  closeSPI();
}

bool BMI160::isOpen(void) const {
  return fd >= 0;
}

// Initialize SPI bus
int BMI160::openSPI(void) {
  // Open SPI device
  fd = open(device, O_RDWR);
  if (fd < 0) { perror("open()"); return -1; }

  // Define SPI protocol settings
  uint8_t mode = SPI_MODE_0;
  uint8_t bits = SPI_BITS_PER_WORD;
  uint32_t speed = SPI_SPEED;

  // Write settings to kernel SPI interface
  if (ioctl(fd, SPI_IOC_WR_MODE, &mode) < 0 ||
      ioctl(fd, SPI_IOC_WR_BITS_PER_WORD, &bits) < 0 ||
      ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed) < 0) {
    perror("ioctl()");
    close(fd);
    fd = -1;
    return -1;
  }

  // Datasheet 3.2.1: the first SPI access after power-up is invalid when the
  // sensor wakes up in I2C mode - perform one dummy read to latch SPI mode.
  uint8_t dummy = 0;
  readReg(BMI160_REG_DUMMY, 1, &dummy);

  return 0;
}

// Close SPI bus
int BMI160::closeSPI(void) {
  if (fd >= 0) {
    close(fd);
    fd = -1;
  }
  return 0;
}

// Read from BMI160 register
int BMI160::readReg(uint8_t reg, uint8_t nbytes) {
  if (nbytes > MAXBUFSIZE) { return -1; }

  uint8_t buf[nbytes+1] = {0}; // Internal buffer with all array elements initialized to 0
  buf[0] = reg | (1<<7); // Address of BMI160 register to read from, with READ bit set to 1

  // Initialize all SPI data transfer settings
  tx[0].tx_buf = (__u64)buf;
  tx[0].rx_buf = (__u64)buf;
  tx[0].len = (__u32)nbytes + 1;
  tx[0].cs_change = 0;
  tx[0].delay_usecs = 0;
  tx[0].speed_hz = SPI_SPEED;
  tx[0].bits_per_word = SPI_BITS_PER_WORD;

  // Start SPI data transfer
  if (ioctl(fd, SPI_IOC_MESSAGE(1), &tx[0]) < 0) { perror("ioctl()"); return -1; }

  // SPI reads return one dummy byte after the address, so the data
  // starts at buf[1]. Copy the data to the external buffer.
  for (int i = 0; i < nbytes; ++i) { buffer[i] = buf[i+1]; }
  return 0;
}

// Same as above, but copies the data to a caller-provided buffer
int BMI160::readReg(uint8_t reg, uint8_t nbytes, uint8_t *outData) {
  if (readReg(reg, nbytes) != 0) { return -1; }
  for (int i = 0; i < nbytes; ++i) { outData[i] = buffer[i]; }
  return 0;
}

// Write to BMI160 register
int BMI160::writeReg(uint8_t reg, uint8_t data) {
  uint8_t buf[2] = {0}; // Internal buffer with all array elements initialized to 0
  buf[0] = reg & ~(1<<7); // Address of BMI160 register to write to, with READ bit set to 0
  buf[1] = data; // Data byte to write to BMI160 register

  // Initialize all SPI data transfer settings
  tx[0].tx_buf = (__u64)buf;
  tx[0].rx_buf = (__u64)buf;
  tx[0].len = (__u32)sizeof(buf);
  tx[0].cs_change = 0;
  tx[0].delay_usecs = 0;
  tx[0].speed_hz = SPI_SPEED;
  tx[0].bits_per_word = SPI_BITS_PER_WORD;

  // Start SPI data transfer
  if (ioctl(fd, SPI_IOC_MESSAGE(1), &tx[0]) < 0) { perror("ioctl()"); return -1; }
  return 0;
}

// Read the 16-bit temperature word (datasheet 2.11.8)
int BMI160::readTemperature(int16_t &raw) {
  if (readReg(BMI160_TEMP_REG, 2) != 0) { return -1; }

  raw = static_cast<int16_t>(buffer[0]) |          // LSB from 0x20
        (static_cast<int16_t>(buffer[1]) << 8);    // MSB from 0x21
  return 0;
}
