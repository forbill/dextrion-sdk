#pragma once
#include <array>
#include <cstddef>
#include <cstring>
#include "dextrion/core/device_definition.hpp"
#include "dextrion/core/result.hpp"
#include "dextrion/services/service_context.hpp"
namespace dextrion {
enum class RelayState : std::uint8_t { Unknown, Off, On };
enum class RelayCommand : std::uint8_t { On, Off, Toggle };
struct RelayStatus { RelayState commanded_state{RelayState::Unknown}; bool output_configured{false}; bool feedback_available{false}; };
class RelayDriver {
public:
 RelayDriver(IGpioService& gpio,const RelayDefinition& definition) noexcept : gpio_(gpio),definition_(definition) {}
 Status begin() noexcept {
  if(!definition_.id||definition_.control_gpio<0)return Status::failure(Error::InvalidArgument,"invalid relay definition");
  if (definition_.active_level == RelayActiveLevel::Unknown) {
   return Status::failure(Error::ConfigurationIncomplete, "relay active level is unknown; output was not configured");
  }
  const auto off = definition_.active_level == RelayActiveLevel::High ? GpioLevel::Low : GpioLevel::High;
  auto s=gpio_.configure_device_output(definition_.control_gpio,off,definition_.id);
  if (!s) return s;
  status_.commanded_state = RelayState::Off;
  status_.output_configured = true;
  return Status::success();
 }
 Status on() noexcept { return set(true); }
 Status off() noexcept { return set(false); }
 Status toggle() noexcept { if(!status_.output_configured)return not_ready();return set(status_.commanded_state!=RelayState::On); }
 RelayStatus state() const noexcept { return status_; }
 const char* id() const noexcept { return definition_.id; }
private:
 Status not_ready()const noexcept{return Status::failure(Error::DeviceNotReady,"relay is not initialized");}
 Status set(bool enabled) noexcept {
  if(!status_.output_configured)return not_ready();
  const bool active_high = definition_.active_level == RelayActiveLevel::High;
  const bool high = enabled ? active_high : !active_high;
  auto s=gpio_.write_output(definition_.control_gpio,high?GpioLevel::High:GpioLevel::Low,definition_.id);
  if (s) {
   status_.commanded_state = enabled ? RelayState::On : RelayState::Off;
  }
  return s;
 }
 IGpioService& gpio_; RelayDefinition definition_{}; RelayStatus status_{};
};
class RelayHandle {
public:
 explicit RelayHandle(RelayDriver* driver=nullptr) noexcept:driver_(driver){}
 Status on() noexcept{return driver_?driver_->on():missing();}
 Status off() noexcept{return driver_?driver_->off():missing();}
 Status toggle() noexcept{return driver_?driver_->toggle():missing();}
 Status inverse() noexcept{return toggle();}
 RelayStatus state()const noexcept{return driver_?driver_->state():RelayStatus{};}
private: static Status missing()noexcept{return Status::failure(Error::DeviceNotFound,"relay device is not registered");} RelayDriver* driver_;
};
class DeviceManager {
public:
 static constexpr std::size_t kMaxRelays=8;
 Status register_relay(RelayDriver& relay) noexcept {
  if(!relay.id()||!*relay.id())return Status::failure(Error::InvalidArgument,"relay id is empty");
  for(std::size_t i=0;i<count_;++i)if(std::strcmp(relays_[i]->id(),relay.id())==0)return Status::failure(Error::DeviceAlreadyRegistered,"relay id already registered");
  if (count_ >= kMaxRelays) {
   return Status::failure(Error::ResourceLimitExceeded, "relay registry is full");
  }
  relays_[count_++] = &relay;
  return Status::success();
 }
 RelayHandle relay(const char* id) noexcept {if(id)for(std::size_t i=0;i<count_;++i)if(std::strcmp(relays_[i]->id(),id)==0)return RelayHandle(relays_[i]);return RelayHandle{};}
 std::size_t relay_count()const noexcept{return count_;}
private: std::array<RelayDriver*,kMaxRelays> relays_{};std::size_t count_{0};
};
}
