#include "dextrion/core/device_manager.hpp"
#include <cassert>
#include <cstring>
class FakeGpio final : public dextrion::IGpioService {
public:
 dextrion::Status configure_input(int,dextrion::GpioPull,const char*) noexcept override{return dextrion::Status::success();}
 dextrion::Status configure_output(int gpio,dextrion::GpioLevel level,const char* owner) noexcept override{configured=true;pin=gpio;last=level;who=owner;return dextrion::Status::success();}
 dextrion::Status configure_device_output(int gpio,dextrion::GpioLevel level,const char* owner) noexcept override{return configure_output(gpio,level,owner);}
 dextrion::Status write_output(int gpio,dextrion::GpioLevel level,const char* owner) noexcept override{if(!configured||gpio!=pin||!who||std::strcmp(who,owner)!=0)return dextrion::Status::failure(dextrion::Error::PinNotClaimed,"not owned");last=level;return dextrion::Status::success();}
 dextrion::Status release(int,const char*) noexcept override{return dextrion::Status::success();}
 dextrion::Status release_owner(const char*) noexcept override{return dextrion::Status::success();}
 bool is_claimed(int gpio)const noexcept override{return configured&&gpio==pin;}
 bool configured{false};int pin{-1};dextrion::GpioLevel last{dextrion::GpioLevel::Low};const char* who{nullptr};
};
int main(){
 FakeGpio gpio;
 dextrion::RelayDefinition unknown{"relay_1",1,47,dextrion::RelayActiveLevel::Unknown};
 dextrion::RelayDriver blocked(gpio,unknown);
 assert(blocked.begin().error==dextrion::Error::ConfigurationIncomplete);
 assert(!gpio.configured); // unknown polarity must never touch GPIO
 dextrion::RelayDefinition active_low{"relay_1",1,47,dextrion::RelayActiveLevel::Low};
 dextrion::RelayDriver relay(gpio,active_low);
 assert(relay.begin()); assert(gpio.configured&&gpio.pin==47&&gpio.last==dextrion::GpioLevel::High);
 dextrion::DeviceManager devices; assert(devices.register_relay(relay));
 assert(devices.relay_count()==1);
 assert(devices.relay("relay_1").on()); assert(gpio.last==dextrion::GpioLevel::Low);
 assert(devices.relay("relay_1").state().commanded_state==dextrion::RelayState::On);
 assert(devices.relay("relay_1").inverse()); assert(gpio.last==dextrion::GpioLevel::High);
 assert(devices.relay("relay_1").off()); assert(gpio.last==dextrion::GpioLevel::High);
 assert(devices.relay("missing").on().error==dextrion::Error::DeviceNotFound);
}
