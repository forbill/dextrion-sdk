#pragma once
#include <array>
#include <cstddef>
#include <cstring>

#include "dextrion/core/device_manager.hpp"

namespace dextrion {

struct CommandResult {
    Status status{Status::success()};
    bool has_state{false};
    RelayState state{RelayState::Unknown};
    constexpr explicit operator bool() const noexcept { return static_cast<bool>(status); }
};

enum class CommandMethodKind : unsigned char { Action, Read };

struct CommandMethod {
    const char* name{nullptr};
    CommandMethodKind kind{CommandMethodKind::Action};
    const char* description{nullptr};
};

class CommandRegistry {
public:
    static constexpr std::size_t kMaxDevices = 16;
    static constexpr std::size_t kDeviceIdCapacity = 32;
    using Handler = Status (*)(void* context, const char* command,
                               CommandResult& result) noexcept;

    Status register_handler(const char* device_id, Handler handler,
                            void* context) noexcept {
        return register_handler(device_id, handler, context, nullptr, 0);
    }

    Status register_handler(const char* device_id, Handler handler, void* context,
                            const CommandMethod* methods,
                            std::size_t method_count) noexcept {
        if (!device_id || !*device_id || !handler || (method_count > 0 && !methods)) {
            return Status::failure(Error::InvalidArgument, "invalid command handler registration");
        }
        const auto length = std::strlen(device_id);
        if (length >= kDeviceIdCapacity) {
            return Status::failure(Error::InvalidArgument, "command device id is too long");
        }
        for (std::size_t i = 0; i < method_count; ++i) {
            if (!methods[i].name || !*methods[i].name || !methods[i].description) {
                return Status::failure(Error::InvalidArgument, "invalid command method metadata");
            }
            for (std::size_t j = 0; j < i; ++j) {
                if (std::strcmp(methods[i].name, methods[j].name) == 0) {
                    return Status::failure(Error::InvalidArgument, "duplicate command method name");
                }
            }
        }
        for (std::size_t i = 0; i < count_; ++i) {
            if (std::strcmp(entries_[i].device_id.data(), device_id) == 0) {
                return Status::failure(Error::DeviceAlreadyRegistered, "command device already registered");
            }
        }
        if (count_ >= kMaxDevices) {
            return Status::failure(Error::ResourceLimitExceeded, "command registry is full");
        }
        auto& entry = entries_[count_++];
        std::memcpy(entry.device_id.data(), device_id, length + 1);
        entry.handler = handler;
        entry.context = context;
        entry.methods = methods;
        entry.method_count = method_count;
        return Status::success();
    }

    Status register_relay(RelayDriver& relay) noexcept {
        static constexpr CommandMethod kRelayMethods[] = {
            {"on", CommandMethodKind::Action, "Turn the relay on"},
            {"off", CommandMethodKind::Action, "Turn the relay off"},
            {"toggle", CommandMethodKind::Action, "Toggle the relay output"},
            {"state", CommandMethodKind::Read, "Read the commanded relay state"},
        };
        return register_handler(relay.id(), &CommandRegistry::dispatch_relay, &relay,
                                kRelayMethods, sizeof(kRelayMethods) / sizeof(kRelayMethods[0]));
    }

    CommandResult execute(const char* device_id, const char* command) const noexcept {
        CommandResult result{};
        if (!device_id || !*device_id || !command || !*command) {
            result.status = Status::failure(Error::InvalidArgument, "device id and command are required");
            return result;
        }
        for (std::size_t i = 0; i < count_; ++i) {
            const auto& entry = entries_[i];
            if (std::strcmp(entry.device_id.data(), device_id) == 0) {
                result.status = entry.handler(entry.context, command, result);
                return result;
            }
        }
        result.status = Status::failure(Error::DeviceNotFound, "command device is not registered");
        return result;
    }

    Status get_methods(const char* device_id, const CommandMethod*& methods,
                       std::size_t& method_count) const noexcept {
        methods = nullptr;
        method_count = 0;
        if (!device_id || !*device_id) {
            return Status::failure(Error::InvalidArgument, "device id is required");
        }
        for (std::size_t i = 0; i < count_; ++i) {
            const auto& entry = entries_[i];
            if (std::strcmp(entry.device_id.data(), device_id) == 0) {
                methods = entry.methods;
                method_count = entry.method_count;
                return Status::success();
            }
        }
        return Status::failure(Error::DeviceNotFound, "command device is not registered");
    }

    // Returns borrowed pointers owned by this registry. Capacity must fit all ids.
    Status get_devices(const char** device_ids, std::size_t capacity,
                       std::size_t& device_count) const noexcept {
        device_count = count_;
        if (count_ > capacity || (count_ > 0 && !device_ids)) {
            return Status::failure(Error::ResourceLimitExceeded, "device id output buffer is too small");
        }
        for (std::size_t i = 0; i < count_; ++i) {
            device_ids[i] = entries_[i].device_id.data();
        }
        return Status::success();
    }

    std::size_t size() const noexcept { return count_; }

private:
    struct Entry {
        std::array<char, kDeviceIdCapacity> device_id{};
        Handler handler{nullptr};
        void* context{nullptr};
        const CommandMethod* methods{nullptr};
        std::size_t method_count{0};
    };

    static Status dispatch_relay(void* context, const char* command,
                                 CommandResult& result) noexcept {
        auto* relay = static_cast<RelayDriver*>(context);
        if (!relay) return Status::failure(Error::DeviceNotReady, "relay command target is unavailable");
        Status status{};
        if (std::strcmp(command, "on") == 0) status = relay->on();
        else if (std::strcmp(command, "off") == 0) status = relay->off();
        else if (std::strcmp(command, "toggle") == 0) status = relay->toggle();
        else if (std::strcmp(command, "state") == 0) {
            result.has_state = true;
            result.state = relay->state().commanded_state;
            return Status::success();
        } else return Status::failure(Error::CommandNotFound, "unknown relay command");
        if (status) {
            result.has_state = true;
            result.state = relay->state().commanded_state;
        }
        return status;
    }

    std::array<Entry, kMaxDevices> entries_{};
    std::size_t count_{0};
};

} // namespace dextrion
