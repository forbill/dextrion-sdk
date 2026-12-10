#pragma once

#include "dextrion/core/result.hpp"

namespace dextrion {

enum class GpioLevel : unsigned char { Low, High };
enum class GpioPull : unsigned char { None, Up, Down };

// Platform boundary: implementations configure the physical GPIO pad.
class IGpioHardware {
public:
    virtual ~IGpioHardware() = default;
    virtual Status configure_input(int gpio, GpioPull pull) noexcept = 0;
    virtual Status configure_output(int gpio, GpioLevel initial_level) noexcept = 0;
    virtual Status write_output(int gpio, GpioLevel level) noexcept = 0;
    virtual Status reset(int gpio) noexcept = 0;
};

} // namespace dextrion
