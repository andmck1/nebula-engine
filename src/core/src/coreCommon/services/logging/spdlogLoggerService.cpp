#include "coreCommon/services/logging/spdlogLoggerService.h"

NS_NEBULA_CORE_BEGIN
SpdlogLoggerService::SpdlogLoggerService(std::string loggerName)
    : consoleLogger_(std::make_unique<SpdlogConsoleLogger>(loggerName))
{
}

ILogger *SpdlogLoggerService::getConsoleLogger()
{
    return consoleLogger_.get();
}
NS_NEBULA_CORE_END
