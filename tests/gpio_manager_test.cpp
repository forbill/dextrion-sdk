#include "dextrion/core/gpio_manager.hpp"
#include "dextrion/boards/waveshare/esp32_s3_relay_1ch_u.hpp"
#include <cassert>
#include <cstring>
int main(){
 dextrion::BoardProfile p{};assert(dextrion::boards::waveshare::esp32_s3_relay_1ch_u::make_profile(p));dextrion::GpioManager g(p);
 assert(!g.claim(47,dextrion::GpioMode::Output,"relay"));assert(!g.claim(19,dextrion::GpioMode::Input,"usb"));assert(!g.claim(3,dextrion::GpioMode::Input,"unknown"));
 assert(g.claim(1,dextrion::GpioMode::Output,"module-a"));assert(g.is_claimed(1));assert(g.mode(1)==dextrion::GpioMode::Output);assert(std::strcmp(g.owner(1),"module-a")==0);
 auto duplicate=g.claim(1,dextrion::GpioMode::Input,"module-b");assert(!duplicate&&duplicate.error==dextrion::Error::PinAlreadyClaimed);
 assert(g.claim(2,dextrion::GpioMode::Input,"module-b"));assert(!g.release(1,"module-b"));assert(g.release(1,"module-a"));assert(!g.is_claimed(1));
 assert(g.claim(1,dextrion::GpioMode::Input,"module-b"));assert(g.release_owner("module-b"));assert(!g.is_claimed(1)&&!g.is_claimed(2));
 assert(!g.claim(1,dextrion::GpioMode::Input,"123456789012345678901234"));
 return 0;
}
