#pragma once

#include "coreCommon/logging/iLogger.h"
#include "coreCommon/services/logging/iLoggerService.h"
#include "coreCommon/services/platform/iInputService.h"
#include "coreCommon/services/platform/iPlatformService.h"
#include "fakes/fakeLoggers.h"

namespace NC = Nebula::Core;

template <typename ServiceInterface> class FakeService : public ServiceInterface
{
    public:
    using Interface = ServiceInterface;
};

class FakeLoggerService final : public FakeService<NC::ILoggerService>
{
    public:
    NC::ILogger *getConsoleLogger() override
    {
        return &consoleLogger;
    }

    FakeLogger consoleLogger;
};

class FakePlatformService final : public FakeService<NC::IPlatformService>
{
    public:
    void createWindow() override {};
    void pollEvents() override {};
    void shutdown() override {};
    bool isExitRequested() override
    {
        return false;
    };
};

class FakeInputService final : public FakeService<NC::IInputService>
{
    public:
    bool isKeyPressed(NC::KeyCode key) override
    {
        return false;
    };
};
