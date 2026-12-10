#include "dextrion/sdk.hpp"
#include "esp_log.h"
using namespace dextrion;
class SensorModule final:public IModule { public: const char* name()const noexcept override{return "sensor";} Status configure(ServiceContext&)override{return Status::success();} Status start(ServiceContext&)override{ESP_LOGI("sensor","started");return Status::success();} Status stop(ServiceContext&)override{ESP_LOGI("sensor","stopped");return Status::success();} };
extern "C" void app_main(){ServiceContext services{};ModuleManager manager(services);static SensorModule sensor;if(!manager.add(sensor))return;const auto r=manager.start_all();if(!r)ESP_LOGE("dextrion","startup failed: %s",r.message);}
