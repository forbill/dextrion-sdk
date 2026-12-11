#include "dextrion/telemetry/device_telemetry_v1_encoder.hpp"
#include <cassert>
#include <cstring>
#include <string>
int main() {
    dextrion::SystemMetricSample samples[10]{};
    const char* keys[] = {
        "core.uptime_seconds","core.heap_free_bytes","core.heap_minimum_bytes",
        "core.heap_largest_block_bytes","core.reset_reason","core.mqtt_sent_count",
        "core.mqtt_error_count","core.reboot_count","core.cpu0_percent","core.cpu1_percent"
    };
    const dextrion::MetricUnit units[] = {
        dextrion::MetricUnit::Seconds,dextrion::MetricUnit::Bytes,dextrion::MetricUnit::Bytes,
        dextrion::MetricUnit::Bytes,dextrion::MetricUnit::Count,dextrion::MetricUnit::Count,
        dextrion::MetricUnit::Count,dextrion::MetricUnit::Count,dextrion::MetricUnit::Percent,
        dextrion::MetricUnit::Percent
    };
    for(std::size_t i=0;i<10;++i){
        samples[i].key=keys[i]; samples[i].unit=units[i];
        samples[i].value=static_cast<double>(i+1);
        samples[i].quality=dextrion::MetricQuality::Good;
    }
    samples[8].quality=dextrion::MetricQuality::Unknown;
    samples[9].quality=dextrion::MetricQuality::Unknown;
    char payload[513]{};
    std::size_t written=0,consumed=0,cursor=0;
    unsigned sequence=1;
    while(cursor<10){
        assert(dextrion::DeviceTelemetryV1Encoder::encode(samples+cursor,10-cursor,
            "slc-44bd8d78076c","0123456789abcdef",sequence++,
            1797033600000LL,1797033600000LL,payload,sizeof(payload),written,consumed));
        assert(written>0&&written<=512&&consumed>0);
        const std::string json(payload,written);
        assert(json.find("\"schema\":\"device.telemetry/1\"")!=std::string::npos);
        assert(json.find("\"hardware_uid\":\"slc-44bd8d78076c\"")!=std::string::npos);
        assert(json.find("\"source_id\":\"device.system\"")!=std::string::npos);
        assert(json.find("\"value_type\":\"number\"")!=std::string::npos);
        assert(json.find("\"quality\":\"good\"")!=std::string::npos);
        assert(json.find("core.uptime_seconds")!=std::string::npos || cursor>0);
        cursor+=consumed;
    }
    assert(cursor==10);
    assert(!dextrion::DeviceTelemetryV1Encoder::encode(samples,10,"bad uid",
        "0123456789abcdef",1,1797033600000LL,1797033600000LL,
        payload,sizeof(payload),written,consumed));
    assert(!dextrion::DeviceTelemetryV1Encoder::encode(samples,10,"slc-44bd8d78076c",
        "0123456789abcdef",0,1797033600000LL,1797033600000LL,
        payload,sizeof(payload),written,consumed));
    return 0;
}