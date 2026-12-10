#include "dextrion/sdk.hpp"
namespace dextrion {
const SdkInfo& info() noexcept {
    static constexpr SdkInfo value{kSdkName,kSdkVersionMajor,kSdkVersionMinor,kSdkVersionPatch};
    return value;
}
}
