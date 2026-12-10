#pragma once

#include "coreCommon/services/iService.h"
#include "coreCommon/platform/iInput.h"
#include "coreCommon/platform/iWindow.h"
#include "namespaces.h"

NS_NEBULA_CORE_BEGIN
class IPlatformService : public IService
{
    public:
    virtual ~IPlatformService() = default;

    virtual void createWindow() = 0;
    virtual void createInput() = 0;
    virtual void pollEvents() = 0;
    virtual void shutdown() = 0;
    virtual bool isExitRequested() = 0;

    virtual IWindow *getWindow() const = 0;
    virtual IInput *getInput() const = 0;
};
NS_NEBULA_CORE_END
