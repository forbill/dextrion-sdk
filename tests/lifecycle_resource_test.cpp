#include "dextrion/core/module_manager.hpp"
#include "dextrion/core/resource_manager.hpp"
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
    Status configure(ServiceContext&s)override{return s.resources->claim(ResourceKind::Gpio,1,name());}
    Status start(ServiceContext&)override{return Status::success();}
    Status stop(ServiceContext&)override{return Status::failure(Error::StopFailed,"hardware did not stop");}
};
int main(){
    constexpr ResourceLimit limits[]={{ResourceKind::Gpio,2,0}};
    ResourceManager resources(limits,1);ServiceContext context{};context.resources=&resources;
    FailingModule failing;ModuleManager first(context);assert(first.add(failing));assert(!first.start_all());
    assert(resources.usage(ResourceKind::Gpio).used==0);
    StopFailureModule stuck;ModuleManager second(context);assert(second.add(stuck));assert(second.start_all());
    assert(!second.stop_all());assert(resources.usage(ResourceKind::Gpio).used==1);
    return 0;
}
