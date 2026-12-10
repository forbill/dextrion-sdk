#include "dextrion/core/gpio_manager.hpp"
#include <cstring>
namespace dextrion {
Status GpioManager::claim(int gpio,GpioMode mode,const char* owner_name) noexcept {
 if(gpio<0||!owner_name||!*owner_name||std::strlen(owner_name)>=24) return Status::failure(Error::InvalidArgument,"invalid GPIO claim");
 const auto* pin=profile_.find_pin(gpio);
 if(!pin||!pin->allocatable||pin->role!=PinRole::User) return Status::failure(Error::PinUnavailable,"GPIO is not allocatable in the active board profile");
 for(const auto& c:claims_) if(c.active&&c.gpio==gpio) return Status::failure(Error::PinAlreadyClaimed,"GPIO is already claimed");
 for(auto& c:claims_) if(!c.active) {
  c.gpio=gpio; c.mode=mode; std::memcpy(c.owner.data(),owner_name,std::strlen(owner_name)+1); c.active=true; return Status::success();
 }
 return Status::failure(Error::PinClaimTableFull,"GPIO claim table is full");
}
Status GpioManager::release(int gpio,const char* owner_name) noexcept {
 if(gpio<0||!owner_name||!*owner_name) return Status::failure(Error::InvalidArgument,"invalid GPIO release");
 for(auto& c:claims_) if(c.active&&c.gpio==gpio&&std::strcmp(c.owner.data(),owner_name)==0) { c.active=false;c.gpio=-1;c.owner[0]='\0';return Status::success(); }
 return Status::failure(Error::PinNotClaimed,"GPIO claim not found for owner");
}
Status GpioManager::release_owner(const char* owner_name) noexcept {
 if(!owner_name||!*owner_name) return Status::failure(Error::InvalidArgument,"invalid GPIO owner");
 for(auto& c:claims_) if(c.active&&std::strcmp(c.owner.data(),owner_name)==0) { c.active=false;c.gpio=-1;c.owner[0]='\0'; }
 return Status::success();
}
bool GpioManager::is_claimed(int gpio) const noexcept { for(const auto& c:claims_) if(c.active&&c.gpio==gpio)return true; return false; }
GpioMode GpioManager::mode(int gpio) const noexcept { for(const auto& c:claims_)if(c.active&&c.gpio==gpio)return c.mode;return GpioMode::Input; }
const char* GpioManager::owner(int gpio) const noexcept { for(const auto& c:claims_)if(c.active&&c.gpio==gpio)return c.owner.data();return nullptr; }
}
