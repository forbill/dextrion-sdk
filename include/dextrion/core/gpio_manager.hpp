#pragma once
#include <array>
#include <cstddef>
#include "dextrion/services/service_context.hpp"
#include "dextrion/core/board_profile.hpp"
namespace dextrion {
class GpioManager final : public IGpioService {
public:
 static constexpr std::size_t kMaxClaims=BoardProfile::kMaxPins;
 explicit GpioManager(const BoardProfile& profile) noexcept : profile_(profile) {}
 Status claim(int gpio,GpioMode mode,const char* owner) noexcept override;
 Status release(int gpio,const char* owner) noexcept override;
 Status release_owner(const char* owner) noexcept override;
 bool is_claimed(int gpio) const noexcept override;
 GpioMode mode(int gpio) const noexcept;
 const char* owner(int gpio) const noexcept;
private:
 struct Claim { int gpio{-1}; GpioMode mode{GpioMode::Input}; std::array<char,24> owner{}; bool active{false}; };
 const BoardProfile& profile_;
 std::array<Claim,kMaxClaims> claims_{};
};
}
