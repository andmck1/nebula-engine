#include "coreCommon/services/serviceLocator.h"

NS_NEBULA_CORE_BEGIN
ILoggerService *ServiceLocator::getLoggingService()
{
    return ServiceLocator::get<ILoggerService>();
}

void ServiceLocator::setLoggingService(ILoggerService *loggingService)
{
    services_[typeid(ILoggerService)] = loggingService;
}

IPlatformService *ServiceLocator::getPlatformService()
{
    return ServiceLocator::get<IPlatformService>();
}

void ServiceLocator::setPlatformService(IPlatformService *platformService)
{
    services_[typeid(IPlatformService)] = platformService;
}
IInputService *ServiceLocator::getInputService()
{
    return ServiceLocator::get<IInputService>();
}

void ServiceLocator::setInputService(IInputService *inputService)
{
    services_[typeid(IInputService)] = inputService;
}
NS_NEBULA_CORE_END
