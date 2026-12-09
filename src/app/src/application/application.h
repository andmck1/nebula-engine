#pragma once

#include "coreCommon/services/logging/iLoggerService.h"
#include "coreCommon/services/platform/iPlatformService.h"
#include "coreCommon/types/returnCodes.h"

#include <CLI/CLI.hpp>

#include <memory>
#include <string>

struct applicationSettings
{
    bool isDebugEnabled_ = false;
};

class application
{
    public:
    nebula::core::returnCode run(int argc, char *argv[]);

    private:
    void processCLI(int argc, char *argv[]);
    void initLogging();
    void initPlatform();

    applicationSettings settings_{};

    std::string name_ = "NebulaEngine";

    // services
    std::unique_ptr<nebula::core::iLoggerService> logger_;
    std::unique_ptr<nebula::core::iPlatformService> platform_;
};
