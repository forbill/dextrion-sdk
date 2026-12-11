#pragma once
#include "dextrion/services/system_metrics_service.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <ctime>
#include <cstring>
#include <string>
namespace dextrion {
class DeviceTelemetryV1Encoder final {
public:
    static constexpr std::size_t kMaxPayloadBytes=512;
    static constexpr std::size_t kMaxMetrics=16;
    static bool encode(const SystemMetricSample* samples,std::size_t count,
        const char* hardware_uid,const char* boot_id,std::uint32_t sequence,
        std::int64_t sampled_at_utc_ms,std::int64_t sent_at_utc_ms,
        char* output,std::size_t capacity,std::size_t& written,
        std::size_t& consumed) noexcept {
        written=0; consumed=0;
        if(!samples||count==0||count>kMaxMetrics||!valid_id(hardware_uid,1,160)||
           !valid_id(boot_id,8,64)||sequence==0||sampled_at_utc_ms<1577836800000LL||
           sent_at_utc_ms<sampled_at_utc_ms||sent_at_utc_ms>4102444799999LL||
           !output||capacity<64)return false;
        char batch_id[96]{};
        const int bn=std::snprintf(batch_id,sizeof(batch_id),"%s-%lu",boot_id,
            static_cast<unsigned long>(sequence));
        if(bn<1||bn>=static_cast<int>(sizeof(batch_id))||!valid_id(batch_id,8,80))return false;
        std::string body;
        body.reserve(kMaxPayloadBytes);
        body="{\"schema\":\"device.telemetry/1\",\"batch_id\":";
        quote(body,batch_id);
        body+=",\"producer\":{\"hardware_uid\":";
        quote(body,hardware_uid);
        body+=",\"source_id\":\"device.system\"},\"boot_id\":";
        quote(body,boot_id);
        body+=",\"sequence\":"+std::to_string(sequence);
        body+=",\"sampled_at\":";
        if(!append_utc(body,sampled_at_utc_ms))return false;
        body+=",\"sent_at\":";
        if(!append_utc(body,sent_at_utc_ms))return false;
        body+=",\"metrics\":[";
        std::size_t accepted=0;
        for(std::size_t i=0;i<count;++i){
            const auto& m=samples[i];
            if(!m.key||m.quality==MetricQuality::Unknown||!std::isfinite(m.value)){consumed=i+1;continue;}
            if(!valid_id(m.key,1,96))return false;
            std::string object;
            object="{\"sample_id\":";
            char sample_id[112]{};
            const int sn=std::snprintf(sample_id,sizeof(sample_id),"%s-%u",batch_id,static_cast<unsigned>(i));
            if(sn<1||sn>=static_cast<int>(sizeof(sample_id)))return false;
            quote(object,sample_id);
            object+=",\"key\":"; quote(object,m.key);
            object+=",\"value_type\":\"number\",\"value\":";
            char number[48]{};
            const int nn=std::snprintf(number,sizeof(number),"%.12g",m.value);
            if(nn<1||nn>=static_cast<int>(sizeof(number)))return false;
            object.append(number,static_cast<std::size_t>(nn));
            object+=",\"unit\":"; quote(object,unit_name(m.unit));
            object+=",\"quality\":\"";
            object+=(m.quality==MetricQuality::Good?"good":"unavailable");
            object+="\"}";
            if(body.size()+object.size()+2>kMaxPayloadBytes){if(!accepted)return false;break;}
            if(accepted)body.push_back(',');
            body+=object;
            ++accepted; consumed=i+1;
        }
        if(!accepted)return false;
        body+="]}";
        if(body.size()>kMaxPayloadBytes||body.size()+1>capacity)return false;
        std::memcpy(output,body.data(),body.size()); output[body.size()]='\0';
        written=body.size(); return true;
    }
private:
    static bool valid_id(const char* v,std::size_t lo,std::size_t hi) noexcept {
        if(!v)return false;
        const auto n=std::strlen(v);
        if(n<lo||n>hi)return false;
        for(std::size_t i=0;i<n;++i){const unsigned char c=static_cast<unsigned char>(v[i]);
            if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||
                 c=='.'||c=='_'||c==':'||c=='-'))return false;}
        return true;
    }
    static void quote(std::string& out,const char* v){
        out.push_back('"');
        for(const unsigned char c:std::string(v)){
            if(c=='"'||c=='\\'){out.push_back('\\');out.push_back(static_cast<char>(c));}
            else if(c<0x20){out+="\\u00";constexpr char h[]="0123456789abcdef";out.push_back(h[c>>4]);out.push_back(h[c&15]);}
            else out.push_back(static_cast<char>(c));
        }
        out.push_back('"');
    }
    static const char* unit_name(MetricUnit u) noexcept {
        switch(u){case MetricUnit::Seconds:return "s";case MetricUnit::Bytes:return "byte";
        case MetricUnit::Count:return "count";case MetricUnit::Percent:return "%";default:return "none";}
    }
    static bool append_utc(std::string& out,std::int64_t ms){
        if(ms<1577836800000LL||ms>4102444799999LL)return false;
        const auto sec=static_cast<std::time_t>(ms/1000);std::tm utc{};
#if defined(_WIN32)
        if(gmtime_s(&utc,&sec)!=0)return false;
#else
        if(!gmtime_r(&sec,&utc))return false;
#endif
        char v[32]{};
        const int n=std::snprintf(v,sizeof(v),"\"%04d-%02d-%02dT%02d:%02d:%02d.%03lldZ\"",
            utc.tm_year+1900,utc.tm_mon+1,utc.tm_mday,utc.tm_hour,utc.tm_min,utc.tm_sec,
            static_cast<long long>(ms%1000));
        if(n<1||n>=static_cast<int>(sizeof(v)))return false;
        out.append(v,static_cast<std::size_t>(n));return true;
    }
};
} // namespace dextrion