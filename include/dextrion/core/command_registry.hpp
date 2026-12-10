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

class CommandRegistry {
public:
    static constexpr std::size_t kMaxDevices = 16;
    static constexpr std::size_t kDeviceIdCapacity = 32;

    using Handler = Status (*)(void* context, const char* command,
                               CommandResult& result) noexcept;

    Status register_handler(const char* device_id, Handler handler,
                            void* context) noexcept {
        if (!device_id || !*device_id || !handler) {
            return Status::failure(Error::InvalidArgument, "invalid command handler registration");
        }
        const auto length = std::strlen(device_id);
        if (length >= kDeviceIdCapacity) {
            return Status::failure(Error::InvalidArgument, "command device id is too long");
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
        return Status::success();
    }

    Status register_relay(RelayDriver& relay) noexcept {
        return register_handler(relay.id(), &CommandRegistry::dispatch_relay, &relay);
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

    std::size_t size() const noexcept { return count_; }

private:
    struct Entry {
        std::array<char, kDeviceIdCapacity> device_id{};
        Handler handler{nullptr};
        void* context{nullptr};
    };

    static Status dispatch_relay(void* context, const char* command,
                                 CommandResult& result) noexcept {
        auto* relay = static_cast<RelayDriver*>(context);
        if (!relay) {
            return Status::failure(Error::DeviceNotReady, "relay command target is unavailable");
        }

        Status status{};
        if (std::strcmp(command, "on") == 0) {
            status = relay->on();
        } else if (std::strcmp(command, "off") == 0) {
            status = relay->off();
        } else if (std::strcmp(command, "toggle") == 0) {
            status = relay->toggle();
        } else if (std::strcmp(command, "state") == 0) {
            result.has_state = true;
            result.state = relay->state().commanded_state;
            return Status::success();
        } else {
            return Status::failure(Error::CommandNotFound, "unknown relay command");
        }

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
