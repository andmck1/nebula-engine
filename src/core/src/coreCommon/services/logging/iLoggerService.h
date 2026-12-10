#pragma once

#include "coreCommon/logging/iLogger.h"
#include "coreCommon/services/iService.h"
#include "namespaces.h"

NS_NEBULA_CORE_BEGIN
class ILoggerService : public IService
{
    public:
    virtual ~ILoggerService() = default;

    virtual ILogger *getConsoleLogger() = 0;
};
NS_NEBULA_CORE_END
