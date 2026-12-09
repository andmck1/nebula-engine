#pragma once

#include "namespaces.h"
#include "coreCommon/services/logging/iLoggerService.h"
#include "coreCommon/services/platform/iPlatformService.h"
#include "coreCommon/services/platform/iInputService.h"

#include <typeindex>
#include <unordered_map>

NS_NEBULA_CORE_BEGIN
class serviceLocator
{
    public:
    static iLoggerService *getLoggingService();
    static void setLoggingService(iLoggerService *loggingService);

    static iPlatformService *getPlatformService();
    static void setPlatformService(iPlatformService *platformService);

    static iInputService *getInputService();
    static void setInputService(iInputService *inputService);

    private:
    // TODO - technically this is restricted to certain types only
    template <typename T> static T *get()
    {
        auto services_iterator = services_.find(std::type_index(typeid(T)));
        if (services_iterator != services_.end())
        {
            return static_cast<T *>(services_iterator->second);
        }
        return nullptr;
    }

    static inline std::unordered_map<std::type_index, void *> services_;
};
NS_NEBULA_CORE_END
