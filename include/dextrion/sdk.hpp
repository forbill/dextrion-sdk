#pragma once
#include <cstdint>
#include "dextrion/core/module_manager.hpp"
#include "dextrion/core/device_manager.hpp"
#include "dextrion/core/command_registry.hpp"
#include "dextrion/services/physical_button_gate.hpp"
#include "dextrion/services/button_service.hpp"
#include "dextrion/services/board_runtime.hpp"
#include "dextrion/services/system_metrics_service.hpp"
#include "dextrion/telemetry/device_telemetry_v1_encoder.hpp"
namespace dextrion {
inline constexpr const char* kSdkName = "DEXTRION SDK";
inline constexpr std::uint32_t kSdkVersionMajor = 0;
inline constexpr std::uint32_t kSdkVersionMinor = 14;
inline constexpr std::uint32_t kSdkVersionPatch = 0;
struct SdkInfo { const char* name; std::uint32_t major; std::uint32_t minor; std::uint32_t patch; };
const SdkInfo& info() noexcept;
} // namespace dextrion
