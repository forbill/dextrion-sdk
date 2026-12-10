#include "dextrion/sdk.hpp"

namespace dextrion {
const SdkInfo& info() noexcept {
    static constexpr SdkInfo sdk_info{kSdkName, kSdkVersionMajor, kSdkVersionMinor, kSdkVersionPatch};
    return sdk_info;
}
} // namespace dextrion
