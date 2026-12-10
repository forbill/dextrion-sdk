#include "dextrion/core/pin_manager.hpp"
#include "dextrion/boards/waveshare/esp32_s3_relay_1ch_u.hpp"
#include <cassert>
int main(){dextrion::BoardProfile p{};assert(dextrion::boards::waveshare::esp32_s3_relay_1ch_u::make_profile(p));dextrion::PinManager pins(p);assert(pins.claim(1,dextrion::PinFunction::GpioOutput,"gpio"));assert(pins.is_claimed(1));auto c=pins.claim(1,dextrion::PinFunction::GpioInput,"other");assert(!c&&c.error==dextrion::Error::PinAlreadyClaimed);assert(!pins.claim(2,dextrion::PinFunction::Uart,"not-explicit"));assert(pins.release(1,"gpio"));}