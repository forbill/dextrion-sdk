#pragma once

#include "dextrion/services/system_metrics_service.hpp"

#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstring>

namespace dextrion {

class UdbV1Encoder final {
public:
    static constexpr std::size_t kMaxPayloadBytes = 512;

    static bool encode(const SystemMetricSample* samples, std::size_t count,
                       const char* hardware_uid, std::int64_t sampled_at_utc_ms,
                       char* output, std::size_t capacity,
                       std::size_t& written, std::size_t& consumed) noexcept {
        written = 0;
        consumed = 0;
        if (!samples || count == 0 || !hardware_uid || !hardware_uid[0] ||
            !output || capacity < 64 || sampled_at_utc_ms < 1577836800000LL ||
            sampled_at_utc_ms > 4102444799999LL) return false;
        const auto uid_len = std::strlen(hardware_uid);
        if (uid_len > 160) return false;
        for (std::size_t i = 0; i < uid_len; ++i) {
            const char c = hardware_uid[i];
            if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
                  c == '-' || c == '_' || c == '.')) return false;
        }

        constexpr char prefix[] = "{\"schema\":\"solarlogger.udb.v1\",\"metrics\":[";
        std::size_t used = sizeof(prefix) - 1;
        if (used + 3 > capacity || used + 2 > kMaxPayloadBytes) return false;
        std::memcpy(output, prefix, used);
        std::size_t accepted = 0;

        for (std::size_t i = 0; i < count; ++i) {
            const auto& metric = samples[i];
            if (!metric.key || metric.quality != MetricQuality::Good) {
                consumed = i + 1;
                continue;
            }
            std::size_t key_len = 0;
            while (key_len <= 96 && metric.key[key_len] != '\0') ++key_len;
            bool valid_key = key_len > 0 && key_len <= 96;
            for (std::size_t k = 0; valid_key && k < key_len; ++k) {
                const char c = metric.key[k];
                valid_key = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
                            c == '.' || c == '_' || c == '-';
            }
            if (!valid_key || !std::isfinite(metric.value)) {
                consumed = i + 1;
                continue;
            }
            char object[448]{};
            const int length = std::snprintf(object, sizeof(object),
                "%s{\"key\":\"%s\",\"value\":%.12g,\"source_uid\":\"%s\",\"quality\":\"ok\",\"sampled_at_utc_ms\":%lld}",
                accepted ? "," : "", metric.key, metric.value, hardware_uid,
                static_cast<long long>(sampled_at_utc_ms));
            if (length < 1 || static_cast<std::size_t>(length) >= sizeof(object)) return false;
            const auto object_len = static_cast<std::size_t>(length);
            if (used + object_len + 3 > capacity ||
                used + object_len + 2 > kMaxPayloadBytes) {
                if (accepted == 0) return false;
                break;
            }
            std::memcpy(output + used, object, object_len);
            used += object_len;
            ++accepted;
            consumed = i + 1;
        }
        if (accepted == 0) return false;
        output[used++] = ']';
        output[used++] = '}';
        output[used] = '\0';
        written = used;
        return true;
    }
};

} // namespace dextrion
