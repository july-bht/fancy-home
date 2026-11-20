#include "gpio.h"
#include <gpiod.h>

static const char* CONSUMER = "fancy-home";

#ifdef GPIOD_V2

GpioLine::GpioLine(const std::string& chipPath, unsigned int offset, Direction direction)
    : offset(offset) {
    chip = gpiod_chip_open(chipPath.c_str());
    if (!chip) {
        return;
    }

    gpiod_line_settings* settings = gpiod_line_settings_new();
    gpiod_line_config* lineConfig = gpiod_line_config_new();
    gpiod_request_config* requestConfig = gpiod_request_config_new();

    if (settings && lineConfig && requestConfig) {
        if (direction == Direction::Input) {
            gpiod_line_settings_set_direction(settings, GPIOD_LINE_DIRECTION_INPUT);
            gpiod_line_settings_set_bias(settings, GPIOD_LINE_BIAS_PULL_UP);
        } else {
            gpiod_line_settings_set_direction(settings, GPIOD_LINE_DIRECTION_OUTPUT);
            gpiod_line_settings_set_output_value(settings, GPIOD_LINE_VALUE_INACTIVE);
        }
        gpiod_line_config_add_line_settings(lineConfig, &this->offset, 1, settings);
        gpiod_request_config_set_consumer(requestConfig, CONSUMER);
        request = gpiod_chip_request_lines(chip, requestConfig, lineConfig);
    }

    gpiod_request_config_free(requestConfig);
    gpiod_line_config_free(lineConfig);
    gpiod_line_settings_free(settings);
}

GpioLine::~GpioLine() {
    if (request) {
        gpiod_line_request_release(request);
    }
    if (chip) {
        gpiod_chip_close(chip);
    }
}

bool GpioLine::isOpen() const {
    return request != nullptr;
}

int GpioLine::read() {
    if (!request) {
        return -1;
    }
    gpiod_line_value value = gpiod_line_request_get_value(request, offset);
    if (value == GPIOD_LINE_VALUE_ERROR) {
        return -1;
    }
    return value == GPIOD_LINE_VALUE_ACTIVE ? 1 : 0;
}

bool GpioLine::write(int value) {
    if (!request) {
        return false;
    }
    gpiod_line_value lineValue = value ? GPIOD_LINE_VALUE_ACTIVE : GPIOD_LINE_VALUE_INACTIVE;
    return gpiod_line_request_set_value(request, offset, lineValue) == 0;
}

#else  // libgpiod v1

GpioLine::GpioLine(const std::string& chipPath, unsigned int offset, Direction direction)
    : offset(offset) {
    chip = gpiod_chip_open(chipPath.c_str());
    if (!chip) {
        return;
    }

    line = gpiod_chip_get_line(chip, offset);
    if (!line) {
        return;
    }

    int result;
    if (direction == Direction::Input) {
        result = gpiod_line_request_input_flags(line, CONSUMER, GPIOD_LINE_REQUEST_FLAG_BIAS_PULL_UP);
    } else {
        result = gpiod_line_request_output(line, CONSUMER, 0);
    }
    if (result < 0) {
        line = nullptr;
    }
}

GpioLine::~GpioLine() {
    if (line) {
        gpiod_line_release(line);
    }
    if (chip) {
        gpiod_chip_close(chip);
    }
}

bool GpioLine::isOpen() const {
    return line != nullptr;
}

int GpioLine::read() {
    if (!line) {
        return -1;
    }
    return gpiod_line_get_value(line);
}

bool GpioLine::write(int value) {
    if (!line) {
        return false;
    }
    return gpiod_line_set_value(line, value) == 0;
}

#endif
