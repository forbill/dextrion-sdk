#pragma once
#include <cstdint>
namespace dextrion {
enum class Error : std::uint8_t {
 Ok=0,InvalidArgument,DuplicateModule,MissingDependency,DependencyCycle,InvalidState,ConfigureFailed,StartFailed,StopFailed,
 ResourceLimitExceeded,ResourceClaimTableFull,ResourceNotClaimed,PinUnavailable,PinAlreadyClaimed,PinNotClaimed,PinClaimTableFull,
 GpioHardwareFailure,PinRouteUnavailable,DeviceNotFound,DeviceAlreadyRegistered,DeviceNotReady,ConfigurationIncomplete,CommandNotFound
};
struct Status {
 Error error{Error::Ok};const char* message{"ok"};
 constexpr bool ok()const noexcept{return error==Error::Ok;}
 constexpr explicit operator bool()const noexcept{return ok();}
 static constexpr Status success()noexcept{return {};}
 static constexpr Status failure(Error e,const char*m)noexcept{return {e,m};}
};
}
