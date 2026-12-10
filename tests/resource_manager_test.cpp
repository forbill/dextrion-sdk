#include "dextrion/core/resource_manager.hpp"
#include <cassert>
using namespace dextrion;
int main() {
    constexpr ResourceLimit limits[] = {
        {ResourceKind::Gpio,2,0},
        {ResourceKind::Uart,3,1},
        {ResourceKind::Power3v3MilliAmps,2000,2000}
    };
    ResourceManager manager(limits,3);
    assert(manager.usage(ResourceKind::Gpio).available==2);
    assert(manager.claim(ResourceKind::Gpio,2,"module-a"));
    assert(manager.usage(ResourceKind::Gpio).available==0);
    assert(!manager.claim(ResourceKind::Gpio,1,"module-b"));
    assert(manager.release_owner("module-a"));
    assert(manager.usage(ResourceKind::Gpio).available==2);
    assert(!manager.release_owner("module-a"));
    assert(!manager.claim(ResourceKind::Uart,3,"uart-module"));
    assert(manager.claim(ResourceKind::Uart,2,"uart-module"));
    assert(manager.release(ResourceKind::Uart,"uart-module"));
    assert(!manager.claim(ResourceKind::Power3v3MilliAmps,1,"external-module"));
    return 0;
}
