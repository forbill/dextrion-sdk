#include "dextrion/core/gpio_manager.hpp"
#include <cstring>
namespace dextrion {
GpioManager::State* GpioManager::free_slot()noexcept{for(auto& s:states_)if(!s.active)return &s;return nullptr;}
GpioManager::State* GpioManager::find_state(int gpio)noexcept{for(auto& s:states_)if(s.active&&s.gpio==gpio)return &s;return nullptr;}
Status GpioManager::configure_input(int gpio,GpioPull pull,const char* name)noexcept{
 auto* slot=free_slot();if(!slot)return Status::failure(Error::PinClaimTableFull,"GPIO state table is full");
 auto r=pins_.claim(gpio,PinFunction::GpioInput,name);if(!r)return r;
 r=hardware_.configure_input(gpio,pull);if(!r){(void)pins_.release(gpio,name);return r;}
 *slot={gpio,GpioMode::Input,true};return Status::success();
}
Status GpioManager::configure_output(int gpio,GpioLevel level,const char* name)noexcept{
 auto* slot=free_slot();if(!slot)return Status::failure(Error::PinClaimTableFull,"GPIO state table is full");
 auto r=pins_.claim(gpio,PinFunction::GpioOutput,name);if(!r)return r;
 r=hardware_.configure_output(gpio,level);if(!r){(void)pins_.release(gpio,name);return r;}
 *slot={gpio,GpioMode::Output,true};return Status::success();
}
Status GpioManager::configure_device_output(int gpio,GpioLevel level,const char* name)noexcept{
 auto* slot=free_slot();if(!slot)return Status::failure(Error::PinClaimTableFull,"GPIO state table is full");
 auto r=pins_.claim_device(gpio,name);if(!r)return r;
 r=hardware_.configure_output(gpio,level);if(!r){(void)pins_.release(gpio,name);return r;}
 *slot={gpio,GpioMode::Output,true};return Status::success();
}
Status GpioManager::write_output(int gpio,GpioLevel level,const char* name)noexcept{
 if(!name||!*name)return Status::failure(Error::InvalidArgument,"invalid GPIO owner");
 auto* state=find_state(gpio);const auto* current=pins_.owner(gpio);
 if(!state||state->mode!=GpioMode::Output||!current||std::strcmp(current,name)!=0)return Status::failure(Error::PinNotClaimed,"GPIO output is not claimed by owner");
 return hardware_.write_output(gpio,level);
}
Status GpioManager::release(int gpio,const char* name)noexcept{
 if(!name||!*name)return Status::failure(Error::InvalidArgument,"invalid GPIO owner");
 auto* s=find_state(gpio);const auto* current=pins_.owner(gpio);
 if(!s||!current||std::strcmp(current,name)!=0)return Status::failure(Error::PinNotClaimed,"GPIO claim not found for owner");
 auto r=hardware_.reset(gpio);if(!r)return r;
 r=pins_.release(gpio,name);if(!r)return r;
 s->active=false;s->gpio=-1;return Status::success();
}
Status GpioManager::release_owner(const char* name)noexcept{
 if(!name||!*name)return Status::failure(Error::InvalidArgument,"invalid GPIO owner");
 Status first=Status::success();
 for(auto& s:states_){if(!s.active)continue;const auto* o=pins_.owner(s.gpio);if(!o||std::strcmp(o,name)!=0)continue;
  auto r=release(s.gpio,name);if(!r&&first)first=r;
 }
 return first;
}
GpioMode GpioManager::mode(int gpio)const noexcept{for(const auto& s:states_)if(s.active&&s.gpio==gpio)return s.mode;return GpioMode::Input;}
}
