#include "coreCommon/services/serviceLocator.h"

#include "fakes/fakeServices.h"
#include <doctest/doctest.h>

namespace nc = Nebula::Core;

// As we change global state in the tests for service locator as it's a
// singleton we create a fixture that sets and resets the state on
// construction/deconstruction
struct ServiceLocatorFixture
{
    nc::ILoggerService *previousLogger;
    nc::IPlatformService *previousPlatform;
    nc::IInputService *previousInput;

    FakeLoggerService logger;
    FakePlatform platform;
    FakeInput input;

    ServiceLocatorFixture()
        : previousLogger(nc::ServiceLocator::getLoggingService()),
          previousPlatform(nc::ServiceLocator::getPlatformService()),
          previousInput(nc::ServiceLocator::getInputService())
    {
        nc::ServiceLocator::setLoggingService(nullptr);
        nc::ServiceLocator::setPlatformService(nullptr);
        nc::ServiceLocator::setInputService(nullptr);
    }

    ~ServiceLocatorFixture()
    {
        nc::ServiceLocator::setLoggingService(previousLogger);
        nc::ServiceLocator::setPlatformService(previousPlatform);
        nc::ServiceLocator::setInputService(previousInput);
    }
};

TEST_CASE_FIXTURE(ServiceLocatorFixture, "ServiceLocator contract")
{
    SUBCASE("Post-condition: Getting an unregistered service returns nullptr")
    {
        CHECK(nc::ServiceLocator::getLoggingService() == nullptr);
        CHECK(nc::ServiceLocator::getPlatformService() == nullptr);
        CHECK(nc::ServiceLocator::getInputService() == nullptr);
    }

    SUBCASE("Post-condition: Get returns what was passed to Set")
    {
        nc::ServiceLocator::setLoggingService(&logger);
        CHECK(nc::ServiceLocator::getLoggingService() == &logger);
        nc::ServiceLocator::setPlatformService(&platform);
        CHECK(nc::ServiceLocator::getPlatformService() == &platform);
        nc::ServiceLocator::setInputService(&input);
        CHECK(nc::ServiceLocator::getInputService() == &input);
    }

    SUBCASE("Post-condition: Setting a nullptr unsets the service")
    {
        nc::ServiceLocator::setLoggingService(nullptr);
        CHECK(nc::ServiceLocator::getLoggingService() == nullptr);
        nc::ServiceLocator::setPlatformService(nullptr);
        CHECK(nc::ServiceLocator::getPlatformService() == nullptr);
        nc::ServiceLocator::setInputService(nullptr);
        CHECK(nc::ServiceLocator::getInputService() == nullptr);
    }
}
