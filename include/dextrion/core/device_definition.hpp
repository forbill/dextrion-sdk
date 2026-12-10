#pragma once
#include <cstddef>
#include <cstdint>
namespace dextrion {
enum class DeviceKind : std::uint8_t { Relay };
struct RelayDefinition {
    const char* id{nullptr};
    std::uint8_t channel{0};
    std::int16_t control_gpio{-1};
    bool active_level_high{true};
    bool active_level_verified{false};
};
}
