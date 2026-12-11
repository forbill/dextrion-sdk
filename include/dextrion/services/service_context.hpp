#pragma once

#include "dextrion/services/resource_service.hpp"
#include "dextrion/services/pin_service.hpp"
#include "dextrion/services/peripheral_services.hpp"
#include "dextrion/core/peripheral_pin_mapper.hpp"
#include "dextrion/services/gpio_hardware.hpp"
#include "dextrion/core/result.hpp"

namespace dextrion {

class DeviceManager;
class CommandRegistry;
class SystemMetricsService;

enum class GpioMode : unsigned char { Input, Output, OpenDrain, Analog, Peripheral };

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void info(const char*, const char*) = 0;
    virtual void error(const char*, const char*) = 0;
};

class IGpioService {
public:
    virtual ~IGpioService() = default;
    virtual Status configure_input(int gpio, GpioPull pull, const char* owner) noexcept = 0;
    // Initial output level is mandatory: there is intentionally no default value.
        virtual Status configure_output(int gpio, GpioLevel initial_level, const char* owner) noexcept = 0;
    virtual Status configure_device_output(int gpio, GpioLevel initial_level, const char* owner) noexcept { return configure_output(gpio, initial_level, owner); }
    virtual Status write_output(int gpio, GpioLevel level, const char* owner) noexcept = 0;
    virtual Status release(int gpio, const char* owner) noexcept = 0;
    virtual Status release_owner(const char* owner) noexcept = 0;
    virtual bool is_claimed(int gpio) const noexcept = 0;
};

class INetworkService { public: virtual ~INetworkService() = default; };
class IMqttService { public: virtual ~IMqttService() = default; };
class IHttpService { public: virtual ~IHttpService() = default; };
class IOtaService { public: virtual ~IOtaService() = default; };
class IStorageService { public: virtual ~IStorageService() = default; };

struct ServiceContext {
    ILogger* logger{nullptr};
    IGpioService* gpio{nullptr};
    DeviceManager* devices{nullptr};
    CommandRegistry* commands{nullptr};
    IPinService* pins{nullptr};
    IPeripheralPinMapper* peripheral_pins{nullptr};
    IUartService* uart{nullptr};
    II2cService* i2c{nullptr};
    ISpiService* spi{nullptr};
    IResourceService* resources{nullptr};
    INetworkService* network{nullptr};
    IMqttService* mqtt{nullptr};
    IHttpService* http{nullptr};
    IOtaService* ota{nullptr};
    IStorageService* storage{nullptr};
    SystemMetricsService* system_metrics{nullptr};
    void* application_context{nullptr};
};

} // namespace dextrion
