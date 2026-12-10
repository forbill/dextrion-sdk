#include "dextrion/core/module_manager.hpp"
#include <cstring>
namespace dextrion {
std::size_t ModuleManager::find(const char* name) const noexcept {
    if (!name) return entries_.size();
    for (std::size_t i = 0; i < entries_.size(); ++i)
        if (std::strcmp(entries_[i].module->name(), name) == 0) return i;
    return entries_.size();
}
Status ModuleManager::add(IModule& module) {
    const char* n = module.name();
    if (!n || !*n) return Status::failure(Error::InvalidArgument, "module name is empty");
    if (find(n) != entries_.size()) return Status::failure(Error::DuplicateModule, "duplicate module name");
    entries_.push_back({&module, ModuleState::Registered});
    order_.clear();
    return Status::success();
}
Status ModuleManager::build_order() {
    order_.clear();
    const std::size_t count = entries_.size();
    std::vector<unsigned char> marks(count, 0);
    for (std::size_t pass = 0; pass < count; ++pass) {
        bool progressed = false;
        for (std::size_t i = 0; i < count; ++i) {
            if (marks[i] != 0) continue;
            const auto deps = entries_[i].module->dependencies();
            bool ready = true;
            for (const auto& dep : deps) {
                const auto d = find(dep.c_str());
                if (d == count) return Status::failure(Error::MissingDependency, "module dependency not registered");
                if (marks[d] != 2) { ready = false; break; }
            }
            if (ready) { marks[i] = 2; order_.push_back(i); progressed = true; }
        }
        if (!progressed) break;
    }
    if (order_.size() != count) return Status::failure(Error::DependencyCycle, "module dependency cycle detected");
    return Status::success();
}
Status ModuleManager::start_all() {
    for (const auto& e : entries_)
        if (e.state == ModuleState::Running || e.state == ModuleState::Configured)
            return Status::failure(Error::InvalidState, "modules already started or configured");
    auto result = build_order();
    if (!result) return result;
    for (const auto i : order_) {
        result = entries_[i].module->configure(services_);
        if (!result) {
            entries_[i].state = ModuleState::Failed;
            for (auto it = order_.rbegin(); it != order_.rend(); ++it) {
                auto& e = entries_[*it];
                if (e.state == ModuleState::Configured) {
                    e.module->stop(services_);
                    e.state = ModuleState::Stopped;
                }
            }
            return Status::failure(Error::ConfigureFailed, result.message);
        }
        entries_[i].state = ModuleState::Configured;
    }
    for (const auto i : order_) {
        result = entries_[i].module->start(services_);
        if (!result) {
            entries_[i].state = ModuleState::Failed;
            for (auto it = order_.rbegin(); it != order_.rend(); ++it) {
                auto& e = entries_[*it];
                if (e.state == ModuleState::Running || e.state == ModuleState::Configured) {
                    e.module->stop(services_);
                    e.state = ModuleState::Stopped;
                }
            }
            return Status::failure(Error::StartFailed, result.message);
        }
        entries_[i].state = ModuleState::Running;
    }
    return Status::success();
}
Status ModuleManager::stop_all() {
    bool failed = false;
    for (auto it = order_.rbegin(); it != order_.rend(); ++it) {
        auto& e = entries_[*it];
        if (e.state == ModuleState::Running || e.state == ModuleState::Configured) {
            const auto result = e.module->stop(services_);
            e.state = result ? ModuleState::Stopped : ModuleState::Failed;
            if (!result) failed = true;
        }
    }
    return failed ? Status::failure(Error::StopFailed, "one or more modules failed to stop") : Status::success();
}
ModuleState ModuleManager::state(const char* name) const noexcept {
    const auto i = find(name);
    return i == entries_.size() ? ModuleState::Failed : entries_[i].state;
}
ModuleHealth ModuleManager::health(const char* name) const noexcept {
    const auto i = find(name);
    if (i == entries_.size()) return {false, "module not found"};
    if (entries_[i].state != ModuleState::Running) return {false, "module is not running"};
    return entries_[i].module->health();
}
}