#pragma once

#include "coreCommon/logging/iLogger.h"
#include "coreCommon/services/logging/iLoggerService.h"
#include "coreCommon/services/platform/iInputService.h"
#include "coreCommon/services/platform/iPlatformService.h"

namespace NC = Nebula::Core;

class fakeLogger final : public NC::iLogger
{
    public:
    void debug(std::string) override{};
    void info(std::string) override{};
    void warning(std::string) override{};
    void error(std::string) override{};

    NC::LoggingLevel getLevel() const override
    {
        return level_;
    };

    void setLevel(NC::LoggingLevel logLevel) override
    {
        level_ = logLevel;
    }
};

class fakeLoggerService final : public NC::iLoggerService
{
    public:
    NC::iLogger *getConsoleLogger() override
    {
        return &consoleLogger;
    }

    fakeLogger consoleLogger;
};

class fakePlatform final : public NC::iPlatformService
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

class fakeInput final : public NC::iInputService
{
    public:
    bool isKeyPressed(NC::KeyCode key) override
    {
        return false;
    };
};
