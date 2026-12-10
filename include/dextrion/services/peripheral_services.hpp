#pragma once
#include <cstdint>
#include "dextrion/core/result.hpp"
namespace dextrion {
struct UartConfig{int controller{0};int tx_gpio{-1};int rx_gpio{-1};std::uint32_t baud_rate{115200};};
struct I2cConfig{int controller{0};int sda_gpio{-1};int scl_gpio{-1};std::uint32_t frequency_hz{100000};};
struct SpiConfig{int controller{0};int mosi_gpio{-1};int miso_gpio{-1};int clock_gpio{-1};int chip_select_gpio{-1};std::uint32_t frequency_hz{1000000};};
class IUartService{public:virtual ~IUartService()=default;virtual Status open(const UartConfig&,const char*owner)noexcept=0;virtual Status close(const char*owner)noexcept=0;};
class II2cService{public:virtual ~II2cService()=default;virtual Status open(const I2cConfig&,const char*owner)noexcept=0;virtual Status close(const char*owner)noexcept=0;};
class ISpiService{public:virtual ~ISpiService()=default;virtual Status open(const SpiConfig&,const char*owner)noexcept=0;virtual Status close(const char*owner)noexcept=0;};
}
