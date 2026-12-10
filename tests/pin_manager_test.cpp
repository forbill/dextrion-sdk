#include "dextrion/core/pin_manager.hpp"
#include "dextrion/boards/waveshare/esp32_s3_relay_1ch_u.hpp"
#include <cassert>
#include <cstring>
int main(){
 dextrion::BoardProfile profile{};assert(dextrion::boards::waveshare::esp32_s3_relay_1ch_u::make_profile(profile));
 dextrion::PinManager pins(profile);
 assert(pins.claim(1,dextrion::PinFunction::Uart,"uart-driver"));
 assert(pins.is_claimed(1));assert(std::strcmp(pins.owner(1),"uart-driver")==0);
 auto conflict=pins.claim(1,dextrion::PinFunction::GpioOutput,"gpio-module");
 assert(!conflict&&conflict.error==dextrion::Error::PinAlreadyClaimed);
 assert(!pins.claim(47,dextrion::PinFunction::GpioOutput,"relay"));
 assert(!pins.claim(3,dextrion::PinFunction::I2c,"i2c-driver"));
 assert(pins.claim(2,dextrion::PinFunction::I2c,"i2c-driver"));
 assert(pins.function(2)==dextrion::PinFunction::I2c);
 assert(!pins.release(2,"wrong-owner"));
 assert(pins.release_owner("uart-driver"));assert(!pins.is_claimed(1));
 assert(pins.is_claimed(2));assert(pins.release(2,"i2c-driver"));assert(!pins.is_claimed(2));
}
