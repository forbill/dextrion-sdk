#pragma once
#include <cstddef>
#include <cstdint>
namespace dextrion {
enum class DeviceKind : std::uint8_t { Relay };
enum class RelayActiveLevel : std::uint8_t { Unknown, Low, High };
struct RelayDefinition {
    const char* id{nullptr};
    std::uint8_t channel{0};
    std::int16_t control_gpio{-1};
    RelayActiveLevel active_level{RelayActiveLevel::Unknown};
};
}
