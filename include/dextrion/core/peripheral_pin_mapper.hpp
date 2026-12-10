#pragma once
#include <array>
#include <cstddef>
#include "dextrion/services/pin_service.hpp"
#include "dextrion/services/resource_service.hpp"
namespace dextrion {
class IPeripheralPinMapper {
public:
 virtual ~IPeripheralPinMapper()=default;
 virtual Status claim_uart(int tx_gpio,int rx_gpio,const char* owner)noexcept=0;
 virtual Status claim_i2c(int sda_gpio,int scl_gpio,const char* owner)noexcept=0;
 virtual Status claim_spi(int mosi_gpio,int miso_gpio,int clock_gpio,int cs_gpio,const char* owner)noexcept=0;
 virtual void release_owner(const char* owner)noexcept=0;
};
class PeripheralPinMapper final:public IPeripheralPinMapper {
public:
 PeripheralPinMapper(IPinService& pins,IResourceService& resources)noexcept:pins_(pins),resources_(resources){}
 Status claim_uart(int,int,const char*)noexcept override;
 Status claim_i2c(int,int,const char*)noexcept override;
 Status claim_spi(int,int,int,int,const char*)noexcept override;
 void release_owner(const char*)noexcept override;
private:
 enum class Kind:unsigned char{Uart,I2c,Spi};
 struct Entry{std::array<char,24> owner{};Kind kind{Kind::Uart};bool active{false};};
 Status claim(Kind,ResourceKind,const int*,const PeripheralSignal*,std::size_t,const char*)noexcept;
 IPinService& pins_;IResourceService& resources_;std::array<Entry,16> entries_{};
};
}
