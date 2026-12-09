#pragma once

#include "coreCommon/logging/iLogger.h"
#include "namespaces.h"

NS_NEBULA_CORE_BEGIN
class iLoggerService
{
    public:
    virtual ~iLoggerService() = default;

    virtual iLogger *getConsoleLogger() = 0;
};
NS_NEBULA_CORE_END
