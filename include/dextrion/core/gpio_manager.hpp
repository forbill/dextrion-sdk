#pragma once
#include <array>
#include <cstddef>
#include "dextrion/services/gpio_hardware.hpp"
#include "dextrion/services/service_context.hpp"
#include "dextrion/core/board_profile.hpp"
#include "dextrion/core/pin_manager.hpp"
namespace dextrion {
class GpioManager final:public IGpioService {
public:
 static constexpr std::size_t kMaxClaims=BoardProfile::kMaxPins;
 GpioManager(PinManager& pins,IGpioHardware& hardware) noexcept:pins_(pins),hardware_(hardware){}
 Status configure_input(int gpio,GpioPull pull,const char* owner) noexcept override;
 Status configure_output(int gpio,GpioLevel initial_level,const char* owner) noexcept override;
 Status configure_device_output(int gpio,GpioLevel initial_level,const char* owner) noexcept override;
 Status write_output(int gpio,GpioLevel level,const char* owner) noexcept override;
 Status release(int gpio,const char* owner) noexcept override;
 Status release_owner(const char* owner) noexcept override;
 bool is_claimed(int gpio)const noexcept override{return pins_.is_claimed(gpio);}
 GpioMode mode(int gpio)const noexcept;
 const char* owner(int gpio)const noexcept{return pins_.owner(gpio);}
private:
 struct State{int gpio{-1};GpioMode mode{GpioMode::Input};bool active{false};};
 State* free_slot() noexcept;
 State* find_state(int gpio) noexcept;
 PinManager& pins_;IGpioHardware& hardware_;std::array<State,kMaxClaims> states_{};
};
}
