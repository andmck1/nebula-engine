#pragma once

#include "coreCommon/logging/spdlogConsoleLogger.h"
#include "coreCommon/services/logging/iLoggerService.h"
#include "namespaces.h"

#include <memory>
#include <string>

NS_NEBULA_CORE_BEGIN
class SpdlogLoggerService final : public ILoggerService
{
    public:
    explicit SpdlogLoggerService(std::string loggerName);

    ILogger *getConsoleLogger() override;

    private:
    std::unique_ptr<SpdlogConsoleLogger> consoleLogger_;
};
NS_NEBULA_CORE_END
