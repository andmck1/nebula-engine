#include "coreCommon/services/serviceLocator.h"

#include "fakes/fakeServices.h"
#include <doctest/doctest.h>

namespace NC = Nebula::Core;

#define SERVICES_FOR_TESTING                                                   \
    FakeLoggerService, FakePlatformService, FakeInputService

TEST_CASE_TEMPLATE(
    "ServiceLocator contract", FakeServiceType, SERVICES_FOR_TESTING
)
{
    using ServiceInterface = typename FakeServiceType::Interface;

    ServiceInterface *const previous =
        NC::ServiceLocator::getService<ServiceInterface>();
    NC::ServiceLocator::setService<ServiceInterface>(nullptr);
    FakeServiceType fakeService = {};

    SUBCASE("Post-condition: Getting an unregistered service returns nullptr")
    {
        CHECK(NC::ServiceLocator::getService<ServiceInterface>() == nullptr);
    }

    SUBCASE("Post-condition: Get returns what was passed to Set")
    {
        NC::ServiceLocator::setService<ServiceInterface>(&fakeService);
        CHECK(
            NC::ServiceLocator::getService<ServiceInterface>() == &fakeService
        );
    }

    SUBCASE("Post-condition: Setting a nullptr unsets the service")
    {
        NC::ServiceLocator::setService<ServiceInterface>(&fakeService);
        NC::ServiceLocator::setService<ServiceInterface>(nullptr);
        CHECK(NC::ServiceLocator::getService<ServiceInterface>() == nullptr);
    }

    NC::ServiceLocator::setService<ServiceInterface>(previous);
}
