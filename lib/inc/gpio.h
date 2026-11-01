#ifndef GPIO_H
#define GPIO_H

#include <string>

struct gpiod_chip;
#ifdef GPIOD_V2
struct gpiod_line_request;
#else
struct gpiod_line;
#endif

// Én GPIO-pin via libgpiod (virker med både v1 og v2)
class GpioLine {
public:
    enum class Direction { Input, Output };

    // Input får intern pull-up, output starter lav
    GpioLine(const std::string& chipPath, unsigned int offset, Direction direction);
    ~GpioLine();

    GpioLine(const GpioLine&) = delete;
    GpioLine& operator=(const GpioLine&) = delete;

    bool isOpen() const;

    // Returnerer 0 eller 1, eller -1 ved fejl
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
