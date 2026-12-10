#pragma once
#include "dextrion/services/resource_service.hpp"
namespace dextrion {
class ILogger { public: virtual ~ILogger()=default; virtual void info(const char*,const char*)=0; virtual void error(const char*,const char*)=0; };
class IGpioService { public: virtual ~IGpioService()=default; };
class INetworkService { public: virtual ~INetworkService()=default; };
class IMqttService { public: virtual ~IMqttService()=default; };
class IHttpService { public: virtual ~IHttpService()=default; };
class IOtaService { public: virtual ~IOtaService()=default; };
class IStorageService { public: virtual ~IStorageService()=default; };
struct ServiceContext {
    ILogger* logger{nullptr};
    IGpioService* gpio{nullptr};
    IResourceService* resources{nullptr};
    INetworkService* network{nullptr};
    IMqttService* mqtt{nullptr};
    IHttpService* http{nullptr};
    IOtaService* ota{nullptr};
    IStorageService* storage{nullptr};
    void* application_context{nullptr};
};
}
