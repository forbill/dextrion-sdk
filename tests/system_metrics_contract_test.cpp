#include "dextrion/telemetry/udb_v1_encoder.hpp"

#include <cassert>
#include <cstring>
#include <string>

int main() {
    dextrion::SystemMetricSample samples[10]{};
    const char* keys[] = {
        "core.uptime_seconds", "core.heap_free_bytes",
        "core.heap_minimum_bytes", "core.heap_largest_block_bytes",
        "core.reset_reason", "core.mqtt_sent_count",
        "core.mqtt_error_count", "core.reboot_count",
        "core.cpu0_percent", "core.cpu1_percent"
    };
    for (std::size_t i = 0; i < 10; ++i) {
        samples[i].key = keys[i];
        samples[i].value = static_cast<double>(i + 1);
        samples[i].quality = dextrion::MetricQuality::Good;
    }
    samples[8].quality = dextrion::MetricQuality::Unknown;
    samples[9].quality = dextrion::MetricQuality::Unknown;

    char payload[512]{};
    std::size_t written = 0;
    std::size_t consumed = 0;
    assert(dextrion::UdbV1Encoder::encode(samples, 10, "slc-44bd8d78076c",
        1797033600000LL, payload, sizeof(payload), written, consumed));
    assert(written > 0 && written <= 512);
    assert(consumed > 0 && consumed <= 10);
    const std::string json(payload, written);
    assert(json.find("\"schema\":\"solarlogger.udb.v1\"") != std::string::npos);
    assert(json.find("\"source_uid\":\"slc-44bd8d78076c\"") != std::string::npos);
    assert(json.find("\"quality\":\"ok\"") != std::string::npos);
    assert(json.find("core.uptime_seconds") != std::string::npos);
    assert(json.find("core.cpu0_percent") == std::string::npos);

    // Continue from the returned cursor; all remaining valid metrics are sent.
    std::size_t total = consumed;
    while (total < 10) {
        std::size_t next_written = 0;
        std::size_t next_consumed = 0;
        const bool ok = dextrion::UdbV1Encoder::encode(samples + total, 10 - total,
            "slc-44bd8d78076c", 1797033610000LL, payload, sizeof(payload),
            next_written, next_consumed);
        total += next_consumed;
        if (!ok) break;
        assert(next_written <= 512);
    }
    assert(total == 10);

    assert(!dextrion::UdbV1Encoder::encode(samples, 10, "bad uid", 1797033600000LL,
        payload, sizeof(payload), written, consumed));
    assert(!dextrion::UdbV1Encoder::encode(samples, 10, "slc-44bd8d78076c",
        0, payload, sizeof(payload), written, consumed));
    return 0;
}
