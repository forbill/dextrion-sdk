#pragma once
#include "dextrion/core/resource_types.hpp"
#include "dextrion/core/result.hpp"
namespace dextrion {
class IResourceService {
public:
    virtual ~IResourceService() = default;
    virtual Status claim(ResourceKind kind, std::uint32_t amount, const char* owner) noexcept = 0;
    virtual Status release(ResourceKind kind, const char* owner) noexcept = 0;
    virtual Status release_owner(const char* owner) noexcept = 0;
    virtual ResourceUsage usage(ResourceKind kind) const noexcept = 0;
};
}
