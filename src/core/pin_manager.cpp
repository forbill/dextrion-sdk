#include "dextrion/core/pin_manager.hpp"
#include <cstring>
namespace dextrion {
Status PinManager::claim(int gpio,PinFunction fn,const char* name) noexcept {
 if(gpio<0||!name||!*name||std::strlen(name)>=24)return Status::failure(Error::InvalidArgument,"invalid pin claim");
 const auto* pin=profile_.find_pin(gpio);
 if(!pin||!pin->allocatable||pin->role!=PinRole::User)return Status::failure(Error::PinUnavailable,"GPIO is not allocatable in active board profile");
 Claim* free=nullptr;
 for(auto& c:claims_){if(c.active&&c.gpio==gpio)return Status::failure(Error::PinAlreadyClaimed,"GPIO is already claimed");if(!c.active&&!free)free=&c;}
 if(!free)return Status::failure(Error::PinClaimTableFull,"pin claim table is full");
 free->gpio=gpio;free->function=fn;std::memcpy(free->owner.data(),name,std::strlen(name)+1);free->active=true;return Status::success();
}
Status PinManager::release(int gpio,const char* name) noexcept {
 if(gpio<0||!name||!*name)return Status::failure(Error::InvalidArgument,"invalid pin release");
 for(auto& c:claims_)if(c.active&&c.gpio==gpio&&std::strcmp(c.owner.data(),name)==0){c.active=false;c.gpio=-1;c.owner[0]='\\0';return Status::success();}
 return Status::failure(Error::PinNotClaimed,"pin claim not found for owner");
}
Status PinManager::release_owner(const char* name) noexcept {
 if(!name||!*name)return Status::failure(Error::InvalidArgument,"invalid pin owner");
 for(auto& c:claims_)if(c.active&&std::strcmp(c.owner.data(),name)==0){c.active=false;c.gpio=-1;c.owner[0]='\\0';}
 return Status::success();
}
bool PinManager::is_claimed(int gpio)const noexcept{for(const auto& c:claims_)if(c.active&&c.gpio==gpio)return true;return false;}
const char* PinManager::owner(int gpio)const noexcept{for(const auto& c:claims_)if(c.active&&c.gpio==gpio)return c.owner.data();return nullptr;}
PinFunction PinManager::function(int gpio)const noexcept{for(const auto& c:claims_)if(c.active&&c.gpio==gpio)return c.function;return PinFunction::Peripheral;}
}
