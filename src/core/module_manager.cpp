#include "dextrion/core/module_manager.hpp"
#include <cstring>
namespace dextrion {
namespace {
Status stop_module(ServiceContext&services,IModule&module){
    const auto result=module.stop(services);
    // Keep claims if stop fails: another module must not take over hardware
    // whose previous owner may still have an active driver.
    if(result&&services.resources)services.resources->release_owner(module.name());
    return result;
}
}
std::size_t ModuleManager::find(const char*n)const noexcept{
    if(!n)return entries_.size();
    for(std::size_t i=0;i<entries_.size();++i)
        if(std::strcmp(entries_[i].module->name(),n)==0)return i;
    return entries_.size();
}
Status ModuleManager::add(IModule&m){
    const char*n=m.name();
    if(!n||!*n)return Status::failure(Error::InvalidArgument,"module name is empty");
    if(find(n)!=entries_.size())return Status::failure(Error::DuplicateModule,"duplicate module name");
    entries_.push_back({&m,ModuleState::Registered});order_.clear();
    return Status::success();
}
Status ModuleManager::build_order(){
    order_.clear();const std::size_t count=entries_.size();std::vector<unsigned char>marks(count,0);
    for(std::size_t pass=0;pass<count;++pass){
        bool progressed=false;
        for(std::size_t i=0;i<count;++i){
            if(marks[i])continue;
            const auto deps=entries_[i].module->dependencies();bool ready=true;
            for(const auto&dep:deps){
                const auto d=find(dep.c_str());
                if(d==count)return Status::failure(Error::MissingDependency,"module dependency not registered");
                if(marks[d]!=2){ready=false;break;}
            }
            if(ready){marks[i]=2;order_.push_back(i);progressed=true;}
        }
        if(!progressed)break;
    }
    return order_.size()==count?Status::success():Status::failure(Error::DependencyCycle,"module dependency cycle detected");
}
Status ModuleManager::start_all(){
    for(const auto&e:entries_)if(e.state==ModuleState::Running||e.state==ModuleState::Configured)
        return Status::failure(Error::InvalidState,"modules already started or configured");
    auto r=build_order();if(!r)return r;
    for(const auto i:order_){
        r=entries_[i].module->configure(services_);
        if(!r){
            stop_module(services_,*entries_[i].module);entries_[i].state=ModuleState::Failed;
            for(auto it=order_.rbegin();it!=order_.rend();++it){
                auto&e=entries_[*it];if(e.state==ModuleState::Configured){
                    stop_module(services_,*e.module);e.state=ModuleState::Stopped;
                }
            }
            return Status::failure(Error::ConfigureFailed,r.message);
        }
        entries_[i].state=ModuleState::Configured;
    }
    for(const auto i:order_){
        r=entries_[i].module->start(services_);
        if(!r){
            stop_module(services_,*entries_[i].module);entries_[i].state=ModuleState::Failed;
            for(auto it=order_.rbegin();it!=order_.rend();++it){
                auto&e=entries_[*it];if(e.state==ModuleState::Running||e.state==ModuleState::Configured){
                    stop_module(services_,*e.module);e.state=ModuleState::Stopped;
                }
            }
            return Status::failure(Error::StartFailed,r.message);
        }
        entries_[i].state=ModuleState::Running;
    }
    return Status::success();
}
Status ModuleManager::stop_all(){
    bool failed=false;
    for(auto it=order_.rbegin();it!=order_.rend();++it){
        auto&e=entries_[*it];
        if(e.state==ModuleState::Running||e.state==ModuleState::Configured){
            const auto r=stop_module(services_,*e.module);
            e.state=r?ModuleState::Stopped:ModuleState::Failed;
            if(!r)failed=true;
        }
    }
    return failed?Status::failure(Error::StopFailed,"one or more modules failed to stop"):Status::success();
}
ModuleState ModuleManager::state(const char*n)const noexcept{
    const auto i=find(n);return i==entries_.size()?ModuleState::Failed:entries_[i].state;
}
ModuleHealth ModuleManager::health(const char*n)const noexcept{
    const auto i=find(n);if(i==entries_.size())return{false,"module not found"};
    if(entries_[i].state!=ModuleState::Running)return{false,"module is not running"};
    return entries_[i].module->health();
}
}
