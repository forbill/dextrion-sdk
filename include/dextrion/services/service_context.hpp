#pragma once
#include "dextrion/services/resource_service.hpp"
#include "dextrion/core/result.hpp"
namespace dextrion {
enum class GpioMode : unsigned char { Input, Output, OpenDrain, Analog, Peripheral };
class ILogger { public: virtual ~ILogger()=default; virtual void info(const char*,const char*)=0; virtual void error(const char*,const char*)=0; };
class IGpioService {
public:
 virtual ~IGpioService()=default;
 virtual Status claim(int gpio,GpioMode mode,const char* owner) noexcept=0;
 virtual Status release(int gpio,const char* owner) noexcept=0;
 virtual Status release_owner(const char* owner) noexcept=0;
 virtual bool is_claimed(int gpio) const noexcept=0;
};
class INetworkService { public: virtual ~INetworkService()=default; };
class IMqttService { public: virtual ~IMqttService()=default; };
class IHttpService { public: virtual ~IHttpService()=default; };
class IOtaService { public: virtual ~IOtaService()=default; };
class IStorageService { public: virtual ~IStorageService()=default; };
struct ServiceContext {
 ILogger* logger{nullptr}; IGpioService* gpio{nullptr}; IResourceService* resources{nullptr};
 INetworkService* network{nullptr}; IMqttService* mqtt{nullptr}; IHttpService* http{nullptr};
 IOtaService* ota{nullptr}; IStorageService* storage{nullptr}; void* application_context{nullptr};
};
}
