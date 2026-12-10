#pragma once

#include "coreCommon/logging/iLogger.h"
#include "coreCommon/logging/iLoggerService.h"
#include "coreCommon/platform/iPlatformService.h"
#include "fakes/fakeLoggers.h"
#include "fakes/fakePlatform.h"

#include <memory>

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
    void createWindow() override
    {
        window_ = std::make_unique<FakeWindow>();
    }

    void createInput() override
    {
        input_ = std::make_unique<FakeInput>();
    }

    void pollEvents() override {};
    void shutdown() override {};

    bool isExitRequested() override
    {
        return false;
    };

    NC::IWindow *getWindow() const override
    {
        return window_.get();
    }

    NC::IInput *getInput() const override
    {
        return input_.get();
    }

    private:
    std::unique_ptr<FakeWindow> window_;
    std::unique_ptr<FakeInput> input_;
};
