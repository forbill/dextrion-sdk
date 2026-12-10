#pragma once
#include <cstdint>
#include "dextrion/core/module_manager.hpp"
#include "dextrion/core/resource_manager.hpp"
#include "dextrion/core/board_profile.hpp"
#include "dextrion/core/gpio_manager.hpp"
#include "dextrion/core/pin_manager.hpp"
namespace dextrion {
inline constexpr const char* kSdkName="DEXTRION SDK";
inline constexpr std::uint32_t kSdkVersionMajor=0,kSdkVersionMinor=8,kSdkVersionPatch=0;
struct SdkInfo{const char* name;std::uint32_t major,minor,patch;};
const SdkInfo& info() noexcept;
}
