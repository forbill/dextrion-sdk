#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include "dextrion/services/resource_service.hpp"
namespace dextrion {
class ResourceManager final : public IResourceService {
public:
    static constexpr std::size_t kMaxClaims = 64;
    ResourceManager(const ResourceLimit* limits, std::size_t count) noexcept;
    Status claim(ResourceKind kind, std::uint16_t amount, const char* owner) noexcept override;
    Status release(ResourceKind kind, const char* owner) noexcept override;
    Status release_owner(const char* owner) noexcept override;
    ResourceUsage usage(ResourceKind kind) const noexcept override;
private:
    struct Claim {
        ResourceKind kind{ResourceKind::Count};
        std::uint16_t amount{0};
        std::array<char, 24> owner{};
        bool active{false};
    };
    const ResourceLimit* limits_;
    std::size_t limit_count_;
    std::array<Claim, kMaxClaims> claims_{};
    const ResourceLimit* find_limit(ResourceKind kind) const noexcept;
    std::uint16_t used(ResourceKind kind) const noexcept;
};
}
