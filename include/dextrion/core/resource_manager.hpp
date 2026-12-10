#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include "dextrion/services/resource_service.hpp"
#include "dextrion/core/board_profile.hpp"
namespace dextrion {
class ResourceManager final : public IResourceService {
public:
    static constexpr std::size_t kMaxClaims = 64;
    static constexpr std::size_t kMaxResourceKinds = 16;
    ResourceManager(const ResourceLimit* limits, std::size_t count) noexcept;
    explicit ResourceManager(const BoardProfile& profile) noexcept : ResourceManager(profile.resource_limits(),profile.resource_limit_count()) {}
    Status update_limit(ResourceKind kind, std::uint32_t capacity, std::uint32_t reserved) noexcept;
    Status claim(ResourceKind kind, std::uint32_t amount, const char* owner) noexcept override;
    Status release(ResourceKind kind, const char* owner) noexcept override;
    Status release_owner(const char* owner) noexcept override;
    ResourceUsage usage(ResourceKind kind) const noexcept override;
private:
    struct Claim {
        ResourceKind kind{ResourceKind::Count};
        std::uint32_t amount{0};
        std::array<char, 24> owner{};
        bool active{false};
    };
    std::array<ResourceLimit, kMaxResourceKinds> limits_{};
    std::size_t limit_count_{0};
    std::array<Claim, kMaxClaims> claims_{};
    const ResourceLimit* find_limit(ResourceKind kind) const noexcept;
    std::uint32_t used(ResourceKind kind) const noexcept;
};
}
