#pragma once
#include <array>
#include <cstddef>
#include "dextrion/core/board_profile.hpp"
#include "dextrion/services/pin_service.hpp"
namespace dextrion {
class PinManager final:public IPinService{
public:static constexpr std::size_t kMaxClaims=BoardProfile::kMaxPins;explicit PinManager(const BoardProfile&p)noexcept:profile_(p){}
 Status claim(int,PinFunction,const char*)noexcept override;
 Status claim_device(int,const char*)noexcept override;
 Status claim_peripheral(int,PinFunction,PeripheralSignal,const char*)noexcept override;
 Status release(int,const char*)noexcept override;Status release_owner(const char*)noexcept override;
 bool is_claimed(int)const noexcept override;const char*owner(int)const noexcept override;PinFunction function(int)const noexcept override;
private:struct Claim{int gpio{-1};PinFunction function{PinFunction::Peripheral};std::array<char,24> owner{};bool active{false};};BoardProfile profile_;std::array<Claim,kMaxClaims> claims_{};
};
}
