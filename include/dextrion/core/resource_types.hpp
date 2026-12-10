#pragma once
#include <cstdint>
namespace dextrion {
enum class ResourceKind : std::uint8_t {
    Gpio, Uart, I2c, Spi, LedcChannel, McpwmUnit, TwaiController,
    I2sPort, AdcUnit, Power3v3MilliAmps, Count
};
struct ResourceLimit {
    ResourceKind kind;
    std::uint16_t capacity;
    std::uint16_t reserved;
};
struct ResourceUsage {
    ResourceKind kind;
    std::uint16_t capacity;
    std::uint16_t reserved;
    std::uint16_t used;
    std::uint16_t available;
};
}
