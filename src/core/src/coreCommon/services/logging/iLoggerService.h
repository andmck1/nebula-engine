#pragma once

#include "coreCommon/logging/iLogger.h"
#include "namespaces.h"

NS_NEBULA_CORE_BEGIN
class ILoggerService
{
    public:
    virtual ~ILoggerService() = default;

    virtual ILogger *getConsoleLogger() = 0;
};
NS_NEBULA_CORE_END
