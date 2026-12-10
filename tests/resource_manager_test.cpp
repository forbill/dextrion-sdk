#include "dextrion/core/resource_manager.hpp"
#include <cassert>
using namespace dextrion;
int main() {
    constexpr ResourceLimit limits[] = {
        {ResourceKind::Gpio,2,0}, {ResourceKind::Uart,3,1},
        {ResourceKind::Power3v3MilliAmps,2000,2000},
        {ResourceKind::InternalHeapBytes,512U*1024U,512U*1024U}
    };
    ResourceManager manager(limits,4);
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
    assert(!manager.claim(ResourceKind::InternalHeapBytes,1,"before-heap-scan"));
    assert(manager.update_limit(ResourceKind::InternalHeapBytes,128U*1024U,16U*1024U));
    assert(manager.usage(ResourceKind::InternalHeapBytes).available==112U*1024U);
    assert(manager.claim(ResourceKind::InternalHeapBytes,100U*1024U,"buffer-pool"));
    assert(!manager.claim(ResourceKind::InternalHeapBytes,13U*1024U,"extra-buffer"));
    assert(!manager.update_limit(ResourceKind::InternalHeapBytes,64U*1024U,16U*1024U));
    assert(manager.release_owner("buffer-pool"));
    return 0;
}
