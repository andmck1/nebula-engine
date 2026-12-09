#include "coreCommon/services/serviceLocator.h"

#include "fakes/fakeServices.h"
#include <doctest/doctest.h>

namespace nc = nebula::core;

// As we change global state in the tests for service locator as it's a
// singleton we create a fixture that sets and resets the state on
// construction/deconstruction
struct serviceLocatorFixture
{
    nc::iLoggerService *previousLogger;
    nc::iPlatformService *previousPlatform;
    nc::iInputService *previousInput;

    fakeLoggerService logger;
    fakePlatform platform;
    fakeInput input;

    serviceLocatorFixture()
        : previousLogger(nc::serviceLocator::getLoggingService()),
          previousPlatform(nc::serviceLocator::getPlatformService()),
          previousInput(nc::serviceLocator::getInputService())
    {
        nc::serviceLocator::setLoggingService(nullptr);
        nc::serviceLocator::setPlatformService(nullptr);
        nc::serviceLocator::setInputService(nullptr);
    }

    ~serviceLocatorFixture()
    {
        nc::serviceLocator::setLoggingService(previousLogger);
        nc::serviceLocator::setPlatformService(previousPlatform);
        nc::serviceLocator::setInputService(previousInput);
    }
};

TEST_CASE_FIXTURE(serviceLocatorFixture, "serviceLocator contract")
{
    SUBCASE("Pre-condition: Getting an unregistered service returns nullptr")
    {
        CHECK(nc::serviceLocator::getLoggingService() == nullptr);
        CHECK(nc::serviceLocator::getPlatformService() == nullptr);
        CHECK(nc::serviceLocator::getInputService() == nullptr);
    }

    SUBCASE("Post-condition: Get returns what was passed to Set")
    {
        nc::serviceLocator::setLoggingService(&logger);
        CHECK(nc::serviceLocator::getLoggingService() == &logger);
        nc::serviceLocator::setPlatformService(&platform);
        CHECK(nc::serviceLocator::getPlatformService() == &platform);
        nc::serviceLocator::setInputService(&input);
        CHECK(nc::serviceLocator::getInputService() == &input);
    }
}
