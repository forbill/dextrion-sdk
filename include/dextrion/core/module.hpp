#pragma once
#include <string>
#include <vector>
#include "dextrion/core/result.hpp"
#include "dextrion/services/service_context.hpp"
namespace dextrion {
enum class ModuleState : unsigned char { Registered, Configured, Running, Stopped, Failed };
struct ModuleHealth { bool healthy{true}; const char* message{"ok"}; };
class IModule { public: virtual ~IModule()=default; virtual const char* name() const noexcept=0; virtual std::vector<std::string> dependencies() const{return {};} virtual Status configure(ServiceContext&)=0; virtual Status start(ServiceContext&)=0; virtual Status stop(ServiceContext&)=0; virtual ModuleHealth health() const{return {};} };
}