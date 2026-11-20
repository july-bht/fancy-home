#ifndef GPIO_H
#define GPIO_H

#include <string>

struct gpiod_chip;
#ifdef GPIOD_V2
struct gpiod_line_request;
#else
struct gpiod_line;
#endif

// One GPIO pin via libgpiod (works with both v1 and v2)
class GpioLine {
public:
    enum class Direction { Input, Output };

    // Input gets internal pull-up, output starts low
    GpioLine(const std::string& chipPath, unsigned int offset, Direction direction);
    ~GpioLine();

    GpioLine(const GpioLine&) = delete;
    GpioLine& operator=(const GpioLine&) = delete;

    bool isOpen() const;

    // Returns 0 or 1, or -1 on error
    int read();

    bool write(int value);

private:
    unsigned int offset;
    gpiod_chip* chip = nullptr;
#ifdef GPIOD_V2
    gpiod_line_request* request = nullptr;
#else
    gpiod_line* line = nullptr;
#endif
};

#endif
