#pragma once
#include <cstdint>
#include "dextrion/core/module_manager.hpp"
#include "dextrion/core/resource_manager.hpp"
#include "dextrion/core/board_profile.hpp"
#include "dextrion/core/gpio_manager.hpp"
#include "dextrion/core/pin_manager.hpp"
#include "dextrion/core/peripheral_pin_mapper.hpp"
#include "dextrion/services/peripheral_services.hpp"
namespace dextrion {
inline constexpr const char* kSdkName="DEXTRION SDK";
inline constexpr std::uint32_t kSdkVersionMajor=0,kSdkVersionMinor=9,kSdkVersionPatch=0;
struct SdkInfo{const char* name;std::uint32_t major,minor,patch;};
const SdkInfo& info() noexcept;
}
