#pragma once

#include "coreCommon/logging/iLogger.h"
#include "coreCommon/services/logging/iLoggerService.h"
#include "coreCommon/services/platform/iInputService.h"
#include "coreCommon/services/platform/iPlatformService.h"

namespace nc = nebula::core;

class fakeLogger final : public nc::iLogger
{
    public:
    void debug(std::string) override{};
    void info(std::string) override{};
    void warning(std::string) override{};
    void error(std::string) override{};

    nc::loggingLevel getLevel() const override
    {
        return level_;
    };

    void setLevel(nc::loggingLevel logLevel) override
    {
        level_ = logLevel;
    }
};

class fakeLoggerService final : public nc::iLoggerService
{
    public:
    nc::iLogger *getConsoleLogger() override
    {
        return &consoleLogger;
    }

    fakeLogger consoleLogger;
};

class fakePlatform final : public nc::iPlatformService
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

class fakeInput final : public nc::iInputService
{
    public:
    bool isKeyPressed(nc::keyCode key) override
    {
        return false;
    };
};
