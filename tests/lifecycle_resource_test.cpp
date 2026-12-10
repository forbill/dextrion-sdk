#include "dextrion/core/module_manager.hpp"
#include "dextrion/core/resource_manager.hpp"
#include "dextrion/core/gpio_manager.hpp"
#include "dextrion/boards/waveshare/esp32_s3_relay_1ch_u.hpp"
#include <cassert>
using namespace dextrion;
class FailingModule final:public IModule{
public:
 const char*name()const noexcept override{return "failing-module";}
 Status configure(ServiceContext&s)override{return s.resources->claim(ResourceKind::Gpio,1,name());}
 Status start(ServiceContext&)override{return Status::failure(Error::StartFailed,"intentional");}
 Status stop(ServiceContext&)override{return Status::success();}
};
class StopFailureModule final:public IModule{
public:
 const char*name()const noexcept override{return "stop-failure-module";}
 Status configure(ServiceContext&s)override{auto r=s.resources->claim(ResourceKind::Gpio,1,name());if(!r)return r;return s.gpio->claim(2,GpioMode::Output,name());}
 Status start(ServiceContext&)override{return Status::success();}
 Status stop(ServiceContext&)override{return Status::failure(Error::StopFailed,"hardware did not stop");}
};
class GpioModule final:public IModule{
public:
 const char*name()const noexcept override{return "gpio-module";}
 Status configure(ServiceContext&s)override{return s.gpio->claim(1,GpioMode::Output,name());}
 Status start(ServiceContext&)override{return Status::success();}
 Status stop(ServiceContext&)override{return Status::success();}
};
int main(){
 constexpr ResourceLimit limits[]={{ResourceKind::Gpio,2,0}};
 ResourceManager resources(limits,1);ServiceContext context{};context.resources=&resources;
 FailingModule failing;ModuleManager first(context);assert(first.add(failing));assert(!first.start_all());assert(resources.usage(ResourceKind::Gpio).used==0);
 BoardProfile profile{};assert(boards::waveshare::esp32_s3_relay_1ch_u::make_profile(profile));GpioManager gpio(profile);context.gpio=&gpio;
 GpioModule normal;ModuleManager normal_manager(context);assert(normal_manager.add(normal));assert(normal_manager.start_all());assert(gpio.is_claimed(1));assert(normal_manager.stop_all());assert(!gpio.is_claimed(1));
 StopFailureModule stuck;ModuleManager second(context);assert(second.add(stuck));assert(second.start_all());assert(gpio.is_claimed(2));assert(!second.stop_all());assert(resources.usage(ResourceKind::Gpio).used==1);assert(gpio.is_claimed(2));
 return 0;
}
