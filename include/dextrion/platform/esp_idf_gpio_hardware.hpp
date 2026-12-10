#pragma once

#include "dextrion/services/gpio_hardware.hpp"

namespace dextrion {

// ESP-IDF 6.x implementation. Keep this adapter out of the platform-neutral core.
class EspIdfGpioHardware final : public IGpioHardware {
public:
    Status configure_input(int gpio, GpioPull pull) noexcept override;
    Status configure_output(int gpio, GpioLevel initial_level) noexcept override;
    Status write_output(int gpio, GpioLevel level) noexcept override;
    Status reset(int gpio) noexcept override;
};

} // namespace dextrion
