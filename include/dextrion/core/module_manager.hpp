#pragma once
#include <cstddef>
#include <vector>
#include "dextrion/core/module.hpp"
namespace dextrion {
class ModuleManager { public: explicit ModuleManager(ServiceContext& s) noexcept:services_(s){} Status add(IModule&); Status start_all(); Status stop_all(); ModuleState state(const char*) const noexcept; ModuleHealth health(const char*) const noexcept; std::size_t size() const noexcept{return entries_.size();}
private: struct Entry{IModule* module;ModuleState state;}; ServiceContext& services_; std::vector<Entry> entries_; std::vector<std::size_t> order_; Status build_order(); std::size_t find(const char*) const noexcept; };
}