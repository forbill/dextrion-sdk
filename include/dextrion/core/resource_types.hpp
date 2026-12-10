#pragma once
#include <cstdint>
namespace dextrion {
enum class ResourceKind : std::uint8_t {
    Gpio, Uart, I2c, Spi, LedcChannel, McpwmUnit, TwaiController,
    I2sPort, AdcUnit, Power3v3MilliAmps, InternalHeapBytes, PsramHeapBytes, Count
};
struct ResourceLimit { ResourceKind kind; std::uint32_t capacity; std::uint32_t reserved; };
struct ResourceUsage { ResourceKind kind; std::uint32_t capacity; std::uint32_t reserved; std::uint32_t used; std::uint32_t available; };
}
