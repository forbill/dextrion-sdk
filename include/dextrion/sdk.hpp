#pragma once

#include <cstdint>

namespace dextrion {
inline constexpr const char* kSdkName = "DEXTRION SDK";
inline constexpr std::uint32_t kSdkVersionMajor = 0;
inline constexpr std::uint32_t kSdkVersionMinor = 1;
inline constexpr std::uint32_t kSdkVersionPatch = 0;

struct SdkInfo {
    const char* name;
    std::uint32_t major;
    std::uint32_t minor;
    std::uint32_t patch;
};

const SdkInfo& info() noexcept;
} // namespace dextrion
