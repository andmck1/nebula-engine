#pragma once

#include "coreCommon/services/serviceLocator.h"
#include "fakes/fakeServices.h"

namespace nc = nebula::core;

// Many concrete services log through the serviceLocator during construction
// and destruction. This registers a fakeLoggerService for the lifetime of the
// fixture and restores whatever was registered before on destruction.
struct scopedFakeLoggerService
{
    nc::iLoggerService *previousLogger;
    fakeLoggerService logger;

    scopedFakeLoggerService()
        : previousLogger(nc::serviceLocator::getLoggingService())
    {
        nc::serviceLocator::setLoggingService(&logger);
    }

    ~scopedFakeLoggerService()
    {
        nc::serviceLocator::setLoggingService(previousLogger);
    }
};
