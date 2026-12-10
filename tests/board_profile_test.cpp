#include "dextrion/core/resource_manager.hpp"
#include "dextrion/boards/waveshare/esp32_s3_relay_1ch_u.hpp"
#include <cassert>
int main(){
    namespace board=dextrion::boards::waveshare::esp32_s3_relay_1ch_u;
    static_assert(board::kCpuCores==2);
    static_assert(board::kPsramBytes==8U*1024U*1024U);
    dextrion::ResourceManager manager(board::kResourceLimits,board::kResourceLimitCount);
    assert(manager.usage(dextrion::ResourceKind::Gpio).available==2);
    assert(manager.usage(dextrion::ResourceKind::Uart).available==2);
    assert(manager.usage(dextrion::ResourceKind::I2c).available==1);
    assert(manager.usage(dextrion::ResourceKind::Spi).available==0);
    assert(manager.usage(dextrion::ResourceKind::LedcChannel).available==2);
    assert(manager.usage(dextrion::ResourceKind::McpwmUnit).available==0);
    assert(manager.usage(dextrion::ResourceKind::TwaiController).available==0);
    assert(manager.usage(dextrion::ResourceKind::I2sPort).available==0);
    assert(manager.usage(dextrion::ResourceKind::Power3v3MilliAmps).available==0);
    assert(manager.usage(dextrion::ResourceKind::InternalHeapBytes).available==0);
    assert(manager.update_limit(dextrion::ResourceKind::InternalHeapBytes,128U*1024U,16U*1024U));
    assert(manager.usage(dextrion::ResourceKind::InternalHeapBytes).available==112U*1024U);
    return 0;
}
