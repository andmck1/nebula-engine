#pragma once

#include "coreCommon/services/platform/iInputService.h"
#include "namespaces.h"
#include <memory>

NS_NEBULA_CORE_BEGIN
class iPlatformService
{
    public:
    virtual ~iPlatformService() = default;

    virtual void createWindow() = 0;
    virtual void pollEvents() = 0;
    virtual void shutdown() = 0;
    virtual bool isExitRequested() = 0;

    std::unique_ptr<iInputService> input;
};
NS_NEBULA_CORE_END
