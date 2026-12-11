#include "dextrion/core/resource_manager.hpp"
#include "dextrion/boards/waveshare/esp32_s3_relay_1ch_u.hpp"
#include <cassert>
#include <cstring>

class CustomBoard final : public dextrion::IBoardProfile {
public:
    dextrion::Status configure(dextrion::BoardProfileBuilder& b) const noexcept override {
        b.identity("custom_controller","DIY","ESP32-S3 custom","esp32s3")
         .soc(45,2,240,true,true).gpio_index_limit(49)
         .memory(8U*1024U*1024U,512U*1024U,16U*1024U,8U*1024U*1024U)
         .electrical(5000,1000)
         .add_pin(4,dextrion::PinRole::User,true,"custom output")
         .add_pin(5,dextrion::PinRole::Reserved,false,"external flash CS")
         .resource(dextrion::ResourceKind::Gpio,49,47)
         .resource(dextrion::ResourceKind::Uart,3,2)
         .resource(dextrion::ResourceKind::InternalHeapBytes,512U*1024U,512U*1024U);
        return dextrion::Status::success();
    }
};

class WaveshareRevB final : public dextrion::boards::waveshare::esp32_s3_relay_1ch_u::Profile {
public:
    dextrion::Status configure(dextrion::BoardProfileBuilder& b) const noexcept override {
        auto status=Profile::configure(b);
        if(!status) return status;
        b.clear_pins().add_pin(7,dextrion::PinRole::User,true,"revision B header");
        return dextrion::Status::success();
    }
};

int main(){
    namespace board=dextrion::boards::waveshare::esp32_s3_relay_1ch_u;
    static_assert(board::kCpuCores==2);
    static_assert(board::kPsramBytes==8U*1024U*1024U);

    dextrion::BoardProfile ready{};
    assert(board::make_profile(ready));
    dextrion::ResourceManager ready_resources(ready);
    assert(ready_resources.usage(dextrion::ResourceKind::Gpio).available==2);
    assert(ready_resources.usage(dextrion::ResourceKind::Uart).available==2);
    assert(ready_resources.usage(dextrion::ResourceKind::I2c).available==1);
    assert(ready_resources.usage(dextrion::ResourceKind::Spi).available==0);
    assert(ready_resources.usage(dextrion::ResourceKind::LedcChannel).available==2);
    assert(ready_resources.usage(dextrion::ResourceKind::McpwmUnit).available==0);
    assert(ready_resources.usage(dextrion::ResourceKind::TwaiController).available==0);
    assert(ready_resources.usage(dextrion::ResourceKind::I2sPort).available==0);
    assert(ready_resources.usage(dextrion::ResourceKind::Power3v3MilliAmps).available==0);
    assert(ready_resources.usage(dextrion::ResourceKind::InternalHeapBytes).available==0);
    assert(ready_resources.update_limit(dextrion::ResourceKind::InternalHeapBytes,128U*1024U,16U*1024U));
    assert(ready_resources.usage(dextrion::ResourceKind::InternalHeapBytes).available==112U*1024U);
    assert(ready.find_pin(47)!=nullptr && !ready.find_pin(47)->allocatable);
    const auto* relay_def=ready.find_relay("relay_1");
    assert(relay_def && relay_def->channel==1 && relay_def->control_gpio==47);
    assert(relay_def->active_level == dextrion::RelayActiveLevel::High);
    assert(ready.find_pin(1)!=nullptr && ready.find_pin(1)->allocatable);
    assert(ready.button_count == 1);
    assert(std::strcmp(ready.buttons[0].id, "boot") == 0);
    assert(ready.buttons[0].gpio == 0 && !ready.buttons[0].active_high);
    assert(ready.buttons[0].pull == dextrion::ButtonPull::Up);
    assert(ready.buttons[0].debounce_ms == 60 && ready.buttons[0].long_press_ms == 10000);
    assert(ready.buttons[0].factory_reset_on_long_press);

    dextrion::BoardProfile revision{};
    assert(dextrion::load_board_profile(WaveshareRevB{},revision));
    assert(revision.find_pin(47)==nullptr);
    assert(revision.find_pin(7)!=nullptr && revision.find_pin(7)->allocatable);

    dextrion::BoardProfile custom{};
    assert(dextrion::load_board_profile(CustomBoard{},custom));
    dextrion::ResourceManager custom_resources(custom);
    assert(custom_resources.usage(dextrion::ResourceKind::Gpio).available==2);
    assert(custom_resources.usage(dextrion::ResourceKind::Uart).available==1);
    assert(custom.find_pin(4)!=nullptr && custom.find_pin(4)->allocatable);
    assert(custom.find_pin(5)!=nullptr && !custom.find_pin(5)->allocatable);

    dextrion::BoardProfileBuilder invalid;
    invalid.identity("bad","DIY","bad","esp32s3").soc(49,2,240,true,true)
           .add_pin(4,dextrion::PinRole::User,true,"one")
           .add_pin(4,dextrion::PinRole::User,true,"duplicate");
    dextrion::BoardProfile rejected{};
    assert(!invalid.build(rejected));

    dextrion::BoardProfileBuilder invalid_route;
    invalid_route.identity("bad_route","DIY","bad route","esp32s3").soc(45,2,240,true,true)
        .add_pin(4,dextrion::PinRole::User,true,"header")
        .add_route(4,dextrion::PinFunction::Uart,dextrion::PeripheralSignal::I2cSda);
    assert(!invalid_route.build(rejected));

    dextrion::BoardProfileBuilder invalid_button;
    invalid_button.identity("bad_button", "DIY", "bad button", "esp32s3").soc(45,2,240,true,true)
        .add_pin(4,dextrion::PinRole::User,true,"header")
        .add_button("boot", 5, false, dextrion::ButtonPull::Up, 60, 10000, true);
    assert(!invalid_button.build(rejected));
    return 0;
}
