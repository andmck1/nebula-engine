#include "coreCommon/services/serviceLocator.h"

NS_NEBULA_CORE_BEGIN
iLoggerService *serviceLocator::getLoggingService()
{
    return serviceLocator::get<iLoggerService>();
}

void serviceLocator::setLoggingService(iLoggerService *loggingService)
{
    services_[typeid(iLoggerService)] = loggingService;
}

iPlatformService *serviceLocator::getPlatformService()
{
    return serviceLocator::get<iPlatformService>();
}

void serviceLocator::setPlatformService(iPlatformService *platformService)
{
    services_[typeid(iPlatformService)] = platformService;
}
iInputService *serviceLocator::getInputService()
{
    return serviceLocator::get<iInputService>();
}

void serviceLocator::setInputService(iInputService *inputService)
{
    services_[typeid(iInputService)] = inputService;
}
NS_NEBULA_CORE_END
