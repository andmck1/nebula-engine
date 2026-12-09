#include "coreCommon/services/serviceLocator.h"

#include "fakes/fakeServices.h"
#include <doctest/doctest.h>

namespace NC = Nebula::Core;

// As we change global state in the tests for service locator as it's a
// singleton we create a fixture that sets and resets the state on
// construction/deconstruction
struct serviceLocatorFixture
{
    NC::iLoggerService *previousLogger;
    NC::iPlatformService *previousPlatform;
    NC::iInputService *previousInput;

    fakeLoggerService logger;
    fakePlatform platform;
    fakeInput input;

    serviceLocatorFixture()
        : previousLogger(NC::serviceLocator::getLoggingService()),
          previousPlatform(NC::serviceLocator::getPlatformService()),
          previousInput(NC::serviceLocator::getInputService())
    {
        NC::serviceLocator::setLoggingService(nullptr);
        NC::serviceLocator::setPlatformService(nullptr);
        NC::serviceLocator::setInputService(nullptr);
    }

    ~serviceLocatorFixture()
    {
        NC::serviceLocator::setLoggingService(previousLogger);
        NC::serviceLocator::setPlatformService(previousPlatform);
        NC::serviceLocator::setInputService(previousInput);
    }
};

TEST_CASE_FIXTURE(serviceLocatorFixture, "serviceLocator contract")
{
    SUBCASE("Pre-condition: Getting an unregistered service returns nullptr")
    {
        CHECK(NC::serviceLocator::getLoggingService() == nullptr);
        CHECK(NC::serviceLocator::getPlatformService() == nullptr);
        CHECK(NC::serviceLocator::getInputService() == nullptr);
    }

    SUBCASE("Post-condition: Get returns what was passed to Set")
    {
        NC::serviceLocator::setLoggingService(&logger);
        CHECK(NC::serviceLocator::getLoggingService() == &logger);
        NC::serviceLocator::setPlatformService(&platform);
        CHECK(NC::serviceLocator::getPlatformService() == &platform);
        NC::serviceLocator::setInputService(&input);
        CHECK(NC::serviceLocator::getInputService() == &input);
    }
}
