#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "dextrion/core/resource_types.hpp"
#include "dextrion/core/device_definition.hpp"
#include "dextrion/core/result.hpp"
#include "dextrion/services/pin_service.hpp"
namespace dextrion {
enum class PinRole : std::uint8_t { User, OnboardPeripheral, BootStrap, Usb, Debug, Reserved };
struct BoardPin { std::int16_t gpio{-1}; PinRole role{PinRole::Reserved}; bool allocatable{false}; const char* function{"unknown"}; };
enum class ButtonPull : std::uint8_t { None, Up, Down };
struct BoardButton { const char* id{nullptr}; std::int16_t gpio{-1}; bool active_high{false}; ButtonPull pull{ButtonPull::Up}; std::uint16_t debounce_ms{60}; std::uint32_t long_press_ms{0}; bool factory_reset_on_long_press{false}; };
struct BoardPinRoute { std::int16_t gpio{-1}; PinFunction function{PinFunction::Peripheral}; PeripheralSignal signal{PeripheralSignal::Pwm}; };
struct BoardIdentity { const char* id{"custom"}; const char* manufacturer{"unknown"}; const char* model{"unknown"}; const char* idf_target{"unknown"}; };
struct SocCapabilities { std::uint8_t gpio_count{0},gpio_index_limit{0},cpu_cores{0}; std::uint16_t cpu_max_mhz{0}; bool wifi{false},bluetooth_le{false}; };
struct BoardMemory { std::uint32_t flash_bytes{0},internal_sram_bytes{0},rtc_sram_bytes{0},psram_bytes{0}; };
struct BoardElectrical { std::uint16_t supply_millivolts{0},regulator_3v3_max_milliamps{0}; };
class BoardProfile {
public:
 static constexpr std::size_t kMaxPins=64,kMaxRoutes=128,kMaxRelays=8,kMaxResources=static_cast<std::size_t>(ResourceKind::Count),kMaxButtons=8;
 BoardIdentity identity{};SocCapabilities soc{};BoardMemory memory{};BoardElectrical electrical{};
 std::array<BoardPin,kMaxPins> pins{};std::size_t pin_count{0};
 std::array<BoardPinRoute,kMaxRoutes> routes{};std::size_t route_count{0};
 std::array<BoardButton,kMaxButtons> buttons{};std::size_t button_count{0};
 std::array<RelayDefinition,kMaxRelays> relays{};std::size_t relay_count{0};
 std::array<ResourceLimit,kMaxResources> resources{};std::size_t resource_count{0};
 const ResourceLimit* resource_limits()const noexcept{return resources.data();}
 std::size_t resource_limit_count()const noexcept{return resource_count;}
 const BoardPin* find_pin(int gpio)const noexcept{for(std::size_t i=0;i<pin_count;++i)if(pins[i].gpio==gpio)return &pins[i];return nullptr;}
 const RelayDefinition* find_relay(const char* id)const noexcept{if(!id)return nullptr;for(std::size_t i=0;i<relay_count;++i)if(relays[i].id&&std::strcmp(relays[i].id,id)==0)return &relays[i];return nullptr;}
 bool supports_route(int gpio,PinFunction fn,PeripheralSignal signal)const noexcept{
  for(std::size_t i=0;i<route_count;++i)if(routes[i].gpio==gpio&&routes[i].function==fn&&routes[i].signal==signal)return true;
  return false;
 }
};
class BoardProfileBuilder {
public:
 BoardProfileBuilder& identity(const char* id,const char* m,const char* model,const char* target)noexcept{profile_.identity={id,m,model,target};return *this;}
 BoardProfileBuilder& soc(std::uint8_t count,std::uint8_t cores,std::uint16_t mhz,bool wifi,bool ble)noexcept{profile_.soc={count,count,cores,mhz,wifi,ble};return *this;}
 BoardProfileBuilder& gpio_index_limit(std::uint8_t n)noexcept{profile_.soc.gpio_index_limit=n;return *this;}
 BoardProfileBuilder& memory(std::uint32_t f,std::uint32_t s,std::uint32_t r,std::uint32_t p)noexcept{profile_.memory={f,s,r,p};return *this;}
 BoardProfileBuilder& electrical(std::uint16_t mv,std::uint16_t ma)noexcept{profile_.electrical={mv,ma};return *this;}
 BoardProfileBuilder& clear_pins()noexcept{profile_.pin_count=0;profile_.route_count=0;profile_.relay_count=0;profile_.button_count=0;return *this;}
 BoardProfileBuilder& add_button(const char* id,int gpio,bool active_high,ButtonPull pull,std::uint16_t debounce_ms,std::uint32_t long_press_ms,bool factory_reset=false)noexcept{
  if(profile_.button_count>=BoardProfile::kMaxButtons||!id||!*id||debounce_ms==0){error_=Status::failure(Error::InvalidArgument,"invalid or full button catalog");return *this;}
  profile_.buttons[profile_.button_count++]={id,static_cast<std::int16_t>(gpio),active_high,pull,debounce_ms,long_press_ms,factory_reset};return *this;
 }
 BoardProfileBuilder& add_pin(int gpio,PinRole role,bool alloc,const char* fn)noexcept{
  if(profile_.pin_count>=BoardProfile::kMaxPins){error_=Status::failure(Error::InvalidArgument,"board profile pin table is full");return *this;}
  profile_.pins[profile_.pin_count++]={static_cast<std::int16_t>(gpio),role,alloc,fn};return *this;
 }
 BoardProfileBuilder& add_relay(const char* id,std::uint8_t channel,int gpio,RelayActiveLevel active_level)noexcept{
  if(profile_.relay_count>=BoardProfile::kMaxRelays||!id||!*id||channel==0){error_=Status::failure(Error::InvalidArgument,"invalid or full relay device catalog");return *this;}
  profile_.relays[profile_.relay_count++]={id,channel,static_cast<std::int16_t>(gpio),active_level};return *this;
 }
 BoardProfileBuilder& add_route(int gpio,PinFunction fn,PeripheralSignal signal)noexcept{
  if(profile_.route_count>=BoardProfile::kMaxRoutes){error_=Status::failure(Error::InvalidArgument,"board profile route table is full");return *this;}
  profile_.routes[profile_.route_count++]={static_cast<std::int16_t>(gpio),fn,signal};return *this;
 }
 BoardProfileBuilder& resource(ResourceKind kind,std::uint32_t cap,std::uint32_t reserved)noexcept{
  auto index=static_cast<std::size_t>(kind);if(index>=BoardProfile::kMaxResources||reserved>cap){error_=Status::failure(Error::InvalidArgument,"invalid resource limit");return *this;}
  for(std::size_t i=0;i<profile_.resource_count;++i)if(profile_.resources[i].kind==kind){profile_.resources[i]={kind,cap,reserved};return *this;}
  if(profile_.resource_count>=BoardProfile::kMaxResources){error_=Status::failure(Error::InvalidArgument,"board profile resource table is full");return *this;}
  profile_.resources[profile_.resource_count++]={kind,cap,reserved};return *this;
 }
 Status build(BoardProfile& out)const noexcept{
  if(!error_)return error_;
  if(!profile_.identity.id||!*profile_.identity.id||!profile_.identity.idf_target||!*profile_.identity.idf_target)return Status::failure(Error::InvalidArgument,"board profile identity and IDF target are required");
  if(!profile_.soc.gpio_count||profile_.soc.gpio_index_limit<profile_.soc.gpio_count||!profile_.soc.cpu_cores||!profile_.soc.cpu_max_mhz)return Status::failure(Error::InvalidArgument,"SoC capabilities are incomplete");
  for(std::size_t i=0;i<profile_.pin_count;++i){const auto&p=profile_.pins[i];if(p.gpio<0||p.gpio>=profile_.soc.gpio_index_limit)return Status::failure(Error::InvalidArgument,"pin is outside declared SoC GPIO range");for(std::size_t j=i+1;j<profile_.pin_count;++j)if(p.gpio==profile_.pins[j].gpio)return Status::failure(Error::InvalidArgument,"GPIO appears more than once in board profile");if(p.allocatable&&p.role!=PinRole::User)return Status::failure(Error::InvalidArgument,"only user-routed pins may be allocatable");}
  for(std::size_t i=0;i<profile_.button_count;++i){const auto&b=profile_.buttons[i];const auto*p=profile_.find_pin(b.gpio);if(!p||!b.id||!*b.id)return Status::failure(Error::InvalidArgument,"button must map to a declared pin and have a valid ID");for(std::size_t j=i+1;j<profile_.button_count;++j)if(std::strcmp(b.id,profile_.buttons[j].id)==0||b.gpio==profile_.buttons[j].gpio)return Status::failure(Error::InvalidArgument,"duplicate board button id or GPIO");}
  for(std::size_t i=0;i<profile_.relay_count;++i){const auto&d=profile_.relays[i];const auto*pin=profile_.find_pin(d.control_gpio);if(!pin||pin->role!=PinRole::OnboardPeripheral||pin->allocatable)return Status::failure(Error::InvalidArgument,"relay must map to a reserved onboard GPIO");for(std::size_t j=i+1;j<profile_.relay_count;++j)if(std::strcmp(d.id,profile_.relays[j].id)==0||d.channel==profile_.relays[j].channel)return Status::failure(Error::InvalidArgument,"duplicate relay id or channel");}
  for(std::size_t i=0;i<profile_.route_count;++i){
   const auto&r=profile_.routes[i];const auto*p=profile_.find_pin(r.gpio);
   if(!p||!p->allocatable||p->role!=PinRole::User)return Status::failure(Error::InvalidArgument,"peripheral route must reference an allocatable user GPIO");
   bool compatible=false;
   switch(r.function){
    case PinFunction::Uart: compatible=r.signal==PeripheralSignal::UartTx||r.signal==PeripheralSignal::UartRx||r.signal==PeripheralSignal::UartRts||r.signal==PeripheralSignal::UartCts;break;
    case PinFunction::I2c: compatible=r.signal==PeripheralSignal::I2cSda||r.signal==PeripheralSignal::I2cScl;break;
    case PinFunction::Spi: compatible=r.signal==PeripheralSignal::SpiMosi||r.signal==PeripheralSignal::SpiMiso||r.signal==PeripheralSignal::SpiClock||r.signal==PeripheralSignal::SpiChipSelect;break;
    case PinFunction::Pwm: compatible=r.signal==PeripheralSignal::Pwm;break;
    case PinFunction::Twai: compatible=r.signal==PeripheralSignal::TwaiTx||r.signal==PeripheralSignal::TwaiRx;break;
    case PinFunction::I2s: compatible=r.signal==PeripheralSignal::I2sDataOut||r.signal==PeripheralSignal::I2sDataIn||r.signal==PeripheralSignal::I2sBitClock||r.signal==PeripheralSignal::I2sWordSelect;break;
    default: compatible=false;break;
   }
   if(!compatible)return Status::failure(Error::InvalidArgument,"peripheral signal does not match route function");
   for(std::size_t j=i+1;j<profile_.route_count;++j)if(r.gpio==profile_.routes[j].gpio&&r.function==profile_.routes[j].function&&r.signal==profile_.routes[j].signal)return Status::failure(Error::InvalidArgument,"duplicate peripheral pin route");
  }
  for(std::size_t i=0;i<profile_.resource_count;++i)if(profile_.resources[i].reserved>profile_.resources[i].capacity)return Status::failure(Error::InvalidArgument,"reserved resource exceeds capacity");
  out=profile_;return Status::success();
 }
private: BoardProfile profile_{};Status error_{};
};
class IBoardProfile{public:virtual ~IBoardProfile()=default;virtual Status configure(BoardProfileBuilder&)const noexcept=0;};
inline Status load_board_profile(const IBoardProfile& src,BoardProfile& out)noexcept{BoardProfileBuilder b;auto s=src.configure(b);if(!s)return s;return b.build(out);}
}
