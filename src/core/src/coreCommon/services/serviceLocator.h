#pragma once

#include "coreCommon/services/iService.h"
#include "namespaces.h"

#include <concepts>
#include <typeindex>
#include <unordered_map>

NS_NEBULA_CORE_BEGIN
class ServiceLocator
{
    public:
    template <typename ServiceType>
        requires std::derived_from<ServiceType, IService>
    static void setService(ServiceType *service)
    {
        services_[typeid(ServiceType)] = service;
    }

    private:
    template <typename ServiceType>
        requires std::derived_from<ServiceType, IService>
    static ServiceType *get()
    {
        auto services_iterator =
            services_.find(std::type_index(typeid(ServiceType)));
        if (services_iterator != services_.end())
        {
            return static_cast<ServiceType *>(services_iterator->second);
        }
        return nullptr;
    }

    static inline std::unordered_map<std::type_index, void *> services_;
};
NS_NEBULA_CORE_END
