#pragma once

#include "coreCommon/logging/iLoggerService.h"
#include "coreCommon/services/serviceLocator.h"
#include "fakes/fakeServices.h"

class ScopedFakeLoggerService final
{
    public:
    ScopedFakeLoggerService()
        : previous_(NC::ServiceLocator::getService<NC::ILoggerService>())
    {
        NC::ServiceLocator::setService<NC::ILoggerService>(&fakeService_);
    }

    ~ScopedFakeLoggerService()
    {
        NC::ServiceLocator::setService<NC::ILoggerService>(previous_);
    }

    ScopedFakeLoggerService(const ScopedFakeLoggerService &) = delete;
    ScopedFakeLoggerService &
    operator=(const ScopedFakeLoggerService &) = delete;

    private:
    NC::ILoggerService *const previous_;
    FakeLoggerService fakeService_ = {};
};
