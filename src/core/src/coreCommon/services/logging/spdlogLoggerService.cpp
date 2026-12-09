#include "coreCommon/services/logging/spdlogLoggerService.h"

NS_NEBULA_CORE_BEGIN
spdlogLoggerService::spdlogLoggerService(std::string loggerName)
    : consoleLogger_(std::make_unique<spdlogConsoleLogger>(loggerName))
{
}

iLogger *spdlogLoggerService::getConsoleLogger()
{
    return consoleLogger_.get();
}
NS_NEBULA_CORE_END
