#include "dextrion/core/peripheral_pin_mapper.hpp"
#include "dextrion/core/pin_manager.hpp"
#include "dextrion/core/resource_manager.hpp"
#include "dextrion/core/board_profile.hpp"
#include <cassert>
using namespace dextrion;
int main(){
 BoardProfileBuilder b;
 b.identity("route-test","test","route board","esp32s3").soc(45,2,240,true,true).gpio_index_limit(49)
  .add_pin(4,PinRole::User,true,"header 4").add_pin(5,PinRole::User,true,"header 5")
  .add_pin(6,PinRole::User,true,"header 6").add_pin(7,PinRole::User,true,"header 7")
  .add_route(4,PinFunction::Uart,PeripheralSignal::UartTx).add_route(5,PinFunction::Uart,PeripheralSignal::UartRx)
  .add_route(4,PinFunction::I2c,PeripheralSignal::I2cSda).add_route(5,PinFunction::I2c,PeripheralSignal::I2cScl)
  .add_route(4,PinFunction::Spi,PeripheralSignal::SpiMosi).add_route(5,PinFunction::Spi,PeripheralSignal::SpiMiso)
  .add_route(6,PinFunction::Spi,PeripheralSignal::SpiClock).add_route(7,PinFunction::Spi,PeripheralSignal::SpiChipSelect)
  .resource(ResourceKind::Uart,2,0).resource(ResourceKind::I2c,2,0).resource(ResourceKind::Spi,2,0);
 BoardProfile p{};assert(b.build(p));
 PinManager pins(p);ResourceManager resources(p);PeripheralPinMapper mapper(pins,resources);
 assert(mapper.claim_uart(4,5,"uart-module"));
 assert(pins.is_claimed(4)&&pins.is_claimed(5));
 assert(resources.usage(ResourceKind::Uart).used==1);
 auto gpio_conflict=pins.claim(4,PinFunction::GpioOutput,"gpio-module");
 assert(!gpio_conflict&&gpio_conflict.error==Error::PinAlreadyClaimed);
 auto duplicate_bus=mapper.claim_uart(6,7,"uart-module");
 assert(!duplicate_bus);
 mapper.release_owner("uart-module");assert(!pins.is_claimed(4));
 assert(resources.release_owner("uart-module"));
 assert(mapper.claim_i2c(4,5,"i2c-module"));
 assert(!mapper.claim_spi(4,5,6,7,"spi-module")); // shared pins are already owned by I2C
 mapper.release_owner("i2c-module");assert(!pins.is_claimed(4));assert(resources.usage(ResourceKind::I2c).used==0);
 assert(mapper.claim_spi(4,5,6,7,"spi-module"));
 assert(resources.usage(ResourceKind::Spi).used==1);
 mapper.release_owner("spi-module");assert(!pins.is_claimed(4));assert(resources.usage(ResourceKind::Spi).used==0);
 assert(!pins.claim_peripheral(6,PinFunction::Uart,PeripheralSignal::UartTx,"unsupported"));
 return 0;
}