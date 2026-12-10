#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "dextrion/core/resource_types.hpp"
#include "dextrion/core/result.hpp"

namespace dextrion {

enum class PinRole : std::uint8_t { User, OnboardPeripheral, BootStrap, Usb, Debug, Reserved };
struct BoardPin {
    std::int16_t gpio{-1};
    PinRole role{PinRole::Reserved};
    bool allocatable{false};
    const char* function{"unknown"};
};
struct BoardIdentity { const char* id{"custom"}; const char* manufacturer{"unknown"}; const char* model{"unknown"}; const char* idf_target{"unknown"}; };
struct SocCapabilities {
    std::uint8_t gpio_count{0}, gpio_index_limit{0}, cpu_cores{0};
    std::uint16_t cpu_max_mhz{0};
    bool wifi{false}, bluetooth_le{false};
};
struct BoardMemory {
    std::uint32_t flash_bytes{0}, internal_sram_bytes{0}, rtc_sram_bytes{0}, psram_bytes{0};
};
struct BoardElectrical {
    std::uint16_t supply_millivolts{0}, regulator_3v3_max_milliamps{0};
};

// A normalized, allocation-free description consumed by all SDK subsystems.
class BoardProfile {
public:
    static constexpr std::size_t kMaxPins=64;
    static constexpr std::size_t kMaxResources=static_cast<std::size_t>(ResourceKind::Count);
    BoardIdentity identity{};
    SocCapabilities soc{};
    BoardMemory memory{};
    BoardElectrical electrical{};
    std::array<BoardPin,kMaxPins> pins{};
    std::size_t pin_count{0};
    std::array<ResourceLimit,kMaxResources> resources{};
    std::size_t resource_count{0};

    const ResourceLimit* resource_limits() const noexcept { return resources.data(); }
    std::size_t resource_limit_count() const noexcept { return resource_count; }
    const BoardPin* find_pin(int gpio) const noexcept {
        for(std::size_t i=0;i<pin_count;++i) if(pins[i].gpio==gpio) return &pins[i];
        return nullptr;
    }
};

class BoardProfileBuilder {
public:
    BoardProfileBuilder& identity(const char* id,const char* manufacturer,const char* model,const char* idf_target) noexcept {
        profile_.identity={id,manufacturer,model,idf_target}; return *this;
    }
    BoardProfileBuilder& soc(std::uint8_t gpio_count,std::uint8_t cores,std::uint16_t max_mhz,bool wifi,bool ble) noexcept {
        profile_.soc={gpio_count,gpio_count,cores,max_mhz,wifi,ble}; return *this;
    }
    BoardProfileBuilder& gpio_index_limit(std::uint8_t exclusive_limit) noexcept { profile_.soc.gpio_index_limit=exclusive_limit; return *this; }
    BoardProfileBuilder& memory(std::uint32_t flash,std::uint32_t internal_sram,std::uint32_t rtc_sram,std::uint32_t psram) noexcept {
        profile_.memory={flash,internal_sram,rtc_sram,psram}; return *this;
    }
    BoardProfileBuilder& electrical(std::uint16_t supply_mv,std::uint16_t regulator_3v3_ma) noexcept {
        profile_.electrical={supply_mv,regulator_3v3_ma}; return *this;
    }
    BoardProfileBuilder& clear_pins() noexcept { profile_.pin_count=0; return *this; }
    BoardProfileBuilder& add_pin(int gpio,PinRole role,bool allocatable,const char* function) noexcept {
        if(profile_.pin_count>=BoardProfile::kMaxPins) { error_=Status::failure(Error::InvalidArgument,"board profile pin table is full"); return *this; }
        profile_.pins[profile_.pin_count++]={static_cast<std::int16_t>(gpio),role,allocatable,function}; return *this;
    }
    BoardProfileBuilder& resource(ResourceKind kind,std::uint32_t capacity,std::uint32_t reserved) noexcept {
        const auto index=static_cast<std::size_t>(kind);
        if(index>=BoardProfile::kMaxResources || reserved>capacity) { error_=Status::failure(Error::InvalidArgument,"invalid resource limit"); return *this; }
        for(std::size_t i=0;i<profile_.resource_count;++i) if(profile_.resources[i].kind==kind) {
            profile_.resources[i]={kind,capacity,reserved}; return *this;
        }
        if(profile_.resource_count>=BoardProfile::kMaxResources) { error_=Status::failure(Error::InvalidArgument,"board profile resource table is full"); return *this; }
        profile_.resources[profile_.resource_count++]={kind,capacity,reserved}; return *this;
    }
    Status build(BoardProfile& output) const noexcept {
        if(!error_) return error_;
        if(!profile_.identity.id || !*profile_.identity.id || !profile_.identity.idf_target || !*profile_.identity.idf_target)
            return Status::failure(Error::InvalidArgument,"board profile identity and IDF target are required");
        if(profile_.soc.gpio_count==0 || profile_.soc.gpio_index_limit<profile_.soc.gpio_count || profile_.soc.cpu_cores==0 || profile_.soc.cpu_max_mhz==0)
            return Status::failure(Error::InvalidArgument,"SoC capabilities are incomplete");
        for(std::size_t i=0;i<profile_.pin_count;++i) {
            const auto& pin=profile_.pins[i];
            if(pin.gpio<0 || pin.gpio>=profile_.soc.gpio_index_limit)
                return Status::failure(Error::InvalidArgument,"pin is outside declared SoC GPIO range");
            for(std::size_t j=i+1;j<profile_.pin_count;++j)
                if(pin.gpio==profile_.pins[j].gpio)
                    return Status::failure(Error::InvalidArgument,"GPIO appears more than once in board profile");
            if(pin.allocatable && pin.role!=PinRole::User)
                return Status::failure(Error::InvalidArgument,"only user-routed pins may be allocatable");
        }
        for(std::size_t i=0;i<profile_.resource_count;++i)
            if(profile_.resources[i].reserved>profile_.resources[i].capacity)
                return Status::failure(Error::InvalidArgument,"reserved resource exceeds capacity");
        output=profile_;
        return Status::success();
    }
private:
    BoardProfile profile_{};
    Status error_{};
};

// Ready-made and custom profiles implement the same configuration contract.
class IBoardProfile {
public:
    virtual ~IBoardProfile()=default;
    virtual Status configure(BoardProfileBuilder& builder) const noexcept=0;
};
inline Status load_board_profile(const IBoardProfile& source,BoardProfile& output) noexcept {
    BoardProfileBuilder builder;
    const auto configured=source.configure(builder);
    if(!configured) return configured;
    return builder.build(output);
}

} // namespace dextrion
