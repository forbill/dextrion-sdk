#include "dextrion/core/resource_manager.hpp"
#include <cstring>
namespace dextrion {
ResourceManager::ResourceManager(const ResourceLimit* limits,std::size_t count) noexcept {
    if(!limits)return;
    limit_count_=count<kMaxResourceKinds?count:kMaxResourceKinds;
    for(std::size_t i=0;i<limit_count_;++i)limits_[i]=limits[i];
}
const ResourceLimit* ResourceManager::find_limit(ResourceKind kind)const noexcept{
    for(std::size_t i=0;i<limit_count_;++i)if(limits_[i].kind==kind)return &limits_[i];
    return nullptr;
}
std::uint32_t ResourceManager::used(ResourceKind kind)const noexcept{
    std::uint64_t total=0;
    for(const auto&c:claims_)if(c.active&&c.kind==kind)total+=c.amount;
    return total>UINT32_MAX?UINT32_MAX:static_cast<std::uint32_t>(total);
}
Status ResourceManager::update_limit(ResourceKind kind,std::uint32_t capacity,std::uint32_t reserved)noexcept{
    if(reserved>capacity)return Status::failure(Error::InvalidArgument,"reserved resource exceeds capacity");
    for(std::size_t i=0;i<limit_count_;++i)if(limits_[i].kind==kind){
        const auto allocatable=capacity-reserved;
        if(used(kind)>allocatable)return Status::failure(Error::ResourceLimitExceeded,"new limit is below existing reservations");
        limits_[i].capacity=capacity;limits_[i].reserved=reserved;
        return Status::success();
    }
    return Status::failure(Error::InvalidArgument,"resource is not defined by the active profile");
}
Status ResourceManager::claim(ResourceKind kind,std::uint32_t amount,const char*owner)noexcept{
    if(!owner||!*owner||std::strlen(owner)>=24||amount==0)
        return Status::failure(Error::InvalidArgument,"invalid resource claim");
    const auto*limit=find_limit(kind);
    if(!limit||limit->reserved>limit->capacity)
        return Status::failure(Error::InvalidArgument,"resource is not defined by the active profile");
    const auto current=used(kind);
    const auto allocatable=limit->capacity-limit->reserved;
    if(amount>allocatable||current>allocatable-amount)
        return Status::failure(Error::ResourceLimitExceeded,"resource budget exceeded");
    for(auto&c:claims_)if(!c.active){
        c.kind=kind;c.amount=amount;c.active=true;
        std::memcpy(c.owner.data(),owner,std::strlen(owner)+1);
        return Status::success();
    }
    return Status::failure(Error::ResourceClaimTableFull,"resource claim table is full");
}
Status ResourceManager::release(ResourceKind kind,const char*owner)noexcept{
    if(!owner||!*owner)return Status::failure(Error::InvalidArgument,"invalid resource owner");
    bool found=false;
    for(auto&c:claims_)if(c.active&&c.kind==kind&&std::strcmp(c.owner.data(),owner)==0){
        c.active=false;c.amount=0;c.owner[0]='\0';found=true;
    }
    return found?Status::success():Status::failure(Error::ResourceNotClaimed,"resource claim not found");
}
Status ResourceManager::release_owner(const char*owner)noexcept{
    if(!owner||!*owner)return Status::failure(Error::InvalidArgument,"invalid resource owner");
    bool found=false;
    for(auto&c:claims_)if(c.active&&std::strcmp(c.owner.data(),owner)==0){
        c.active=false;c.amount=0;c.owner[0]='\0';found=true;
    }
    return found?Status::success():Status::failure(Error::ResourceNotClaimed,"resource claims not found");
}
ResourceUsage ResourceManager::usage(ResourceKind kind)const noexcept{
    const auto*limit=find_limit(kind);
    if(!limit)return{kind,0,0,0,0};
    const auto current=used(kind);
    const auto allocatable=limit->reserved<=limit->capacity?limit->capacity-limit->reserved:0U;
    const auto free=current>=allocatable?0U:allocatable-current;
    return{kind,limit->capacity,limit->reserved,current,free};
}
}
