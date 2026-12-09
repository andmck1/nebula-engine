#pragma once

#include "coreCommon/services/serviceLocator.h"
#include "fakes/fakeServices.h"

namespace nc = Nebula::Core;

// Many concrete services log through the ServiceLocator during construction
// and destruction. This registers a FakeLoggerService for the lifetime of the
// fixture and restores whatever was registered before on destruction.
struct ScopedFakeLoggerService
{
    nc::ILoggerService *previousLogger;
    FakeLoggerService logger;

    ScopedFakeLoggerService()
        : previousLogger(nc::ServiceLocator::getLoggingService())
    {
        nc::ServiceLocator::setLoggingService(&logger);
    }

    ~ScopedFakeLoggerService()
    {
        nc::ServiceLocator::setLoggingService(previousLogger);
    }
};
