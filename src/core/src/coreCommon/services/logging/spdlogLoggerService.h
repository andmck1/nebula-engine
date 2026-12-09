#pragma once

#include "coreCommon/logging/spdlogConsoleLogger.h"
#include "coreCommon/services/logging/iLoggerService.h"
#include "namespaces.h"

#include <memory>
#include <string>

NS_NEBULA_CORE_BEGIN
class spdlogLoggerService final : public iLoggerService
{
    public:
    explicit spdlogLoggerService(std::string loggerName);

    iLogger *getConsoleLogger() override;

    private:
    std::unique_ptr<spdlogConsoleLogger> consoleLogger_;
};
NS_NEBULA_CORE_END
