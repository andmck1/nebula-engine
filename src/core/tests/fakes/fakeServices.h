#pragma once

#include "coreCommon/logging/iLogger.h"
#include "coreCommon/services/logging/iLoggerService.h"
#include "coreCommon/services/platform/iInputService.h"
#include "coreCommon/services/platform/iPlatformService.h"

namespace nc = Nebula::Core;

class FakeLogger final : public nc::ILogger
{
    public:
    void debug(std::string) override{};
    void info(std::string) override{};
    void warning(std::string) override{};
    void error(std::string) override{};

    nc::LoggingLevel getLevel() const override
    {
        return level_;
    };

    void setLevel(nc::LoggingLevel logLevel) override
    {
        level_ = logLevel;
    }
};

class FakeLoggerService final : public nc::ILoggerService
{
    public:
    nc::ILogger *getConsoleLogger() override
    {
        return &consoleLogger;
    }

    FakeLogger consoleLogger;
};

class FakePlatform final : public nc::IPlatformService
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

class FakeInput final : public nc::IInputService
{
    public:
    bool isKeyPressed(nc::KeyCode key) override
    {
        return false;
    };
};
