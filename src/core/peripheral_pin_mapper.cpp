#include "dextrion/core/peripheral_pin_mapper.hpp"
#include <cstring>
namespace dextrion {
Status PeripheralPinMapper::claim(Kind k,ResourceKind resource,const int*gpios,const PeripheralSignal*signals,std::size_t count,const char*owner)noexcept{
 if(!owner||!*owner||std::strlen(owner)>=24)return Status::failure(Error::InvalidArgument,"invalid peripheral owner");
 Entry*slot=nullptr;for(auto&e:entries_){if(e.active&&e.kind==k&&std::strcmp(e.owner.data(),owner)==0)return Status::failure(Error::InvalidState,"module already claimed this peripheral type");if(!e.active&&!slot)slot=&e;}
 if(!slot)return Status::failure(Error::ResourceClaimTableFull,"peripheral pin claim table is full");
 auto r=resources_.claim(resource,1,owner);if(!r)return r;
 std::size_t claimed=0;
 for(;claimed<count;++claimed){r=pins_.claim_peripheral(gpios[claimed],k==Kind::Uart?PinFunction::Uart:k==Kind::I2c?PinFunction::I2c:PinFunction::Spi,signals[claimed],owner);if(!r)break;}
 if(claimed!=count){while(claimed>0){--claimed;(void)pins_.release(gpios[claimed],owner);}(void)resources_.release(resource,owner);return r;}
 slot->kind=k;std::memcpy(slot->owner.data(),owner,std::strlen(owner)+1);slot->active=true;return Status::success();
}
Status PeripheralPinMapper::claim_uart(int tx,int rx,const char*owner)noexcept{const int p[]={tx,rx};const PeripheralSignal s[]={PeripheralSignal::UartTx,PeripheralSignal::UartRx};return claim(Kind::Uart,ResourceKind::Uart,p,s,2,owner);}
Status PeripheralPinMapper::claim_i2c(int sda,int scl,const char*owner)noexcept{const int p[]={sda,scl};const PeripheralSignal s[]={PeripheralSignal::I2cSda,PeripheralSignal::I2cScl};return claim(Kind::I2c,ResourceKind::I2c,p,s,2,owner);}
Status PeripheralPinMapper::claim_spi(int mosi,int miso,int clock,int cs,const char*owner)noexcept{const int p[]={mosi,miso,clock,cs};const PeripheralSignal s[]={PeripheralSignal::SpiMosi,PeripheralSignal::SpiMiso,PeripheralSignal::SpiClock,PeripheralSignal::SpiChipSelect};return claim(Kind::Spi,ResourceKind::Spi,p,s,4,owner);}
void PeripheralPinMapper::release_owner(const char*owner)noexcept{if(!owner||!*owner)return;(void)pins_.release_owner(owner);(void)resources_.release_owner(owner);for(auto&e:entries_)if(e.active&&std::strcmp(e.owner.data(),owner)==0){e.active=false;e.owner[0]=0;}}
}
