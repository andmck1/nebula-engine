#pragma once

#include "coreCommon/services/logging/iLoggerService.h"
#include "coreCommon/services/platform/iPlatformService.h"
#include "coreCommon/types/returnCodes.h"

#include <CLI/CLI.hpp>

#include <memory>
#include <string>

struct ApplicationSettings
{
    bool isDebugEnabled_ = false;
};

class Application
{
    public:
    Nebula::Core::ReturnCode run(int argc, char *argv[]);

    private:
    void processCLI(int argc, char *argv[]);
    void initLogging();
    void initPlatform();

    ApplicationSettings settings_{};

    std::string name_ = "NebulaEngine";

    // services
    std::unique_ptr<Nebula::Core::ILoggerService> loggerService_;
    std::unique_ptr<Nebula::Core::IPlatformService> platformService_;
};
