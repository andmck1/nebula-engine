#pragma once

#include "coreCommon/services/serviceLocator.h"
#include "fakes/fakeServices.h"

namespace NC = Nebula::Core;

// Many concrete services log through the serviceLocator during construction
// and destruction. This registers a fakeLoggerService for the lifetime of the
// fixture and restores whatever was registered before on destruction.
struct scopedFakeLoggerService
{
    NC::iLoggerService *previousLogger;
    fakeLoggerService logger;

    scopedFakeLoggerService()
        : previousLogger(NC::serviceLocator::getLoggingService())
    {
        NC::serviceLocator::setLoggingService(&logger);
    }

    ~scopedFakeLoggerService()
    {
        NC::serviceLocator::setLoggingService(previousLogger);
    }
};
