#pragma once

#include "coreCommon/platform/iPlatformService.h"
#include "fakes/scopedFakeLoggerService.h"
#include <doctest/doctest.h>

TEST_CASE_TEMPLATE_DEFINE(
    "IPlatformService contract", Fixture, iplatformservice_contract
)
{
    const ScopedFakeLoggerService loggerService = {};

    Fixture fixture = Fixture({});
    NC::IPlatformService &service = fixture;

    SUBCASE("Post-condition: createWindow makes an initialised window available")
    {
        service.createWindow();
        NC::IWindow *const window = service.getWindow();
        REQUIRE(window != nullptr);
        CHECK(window->getIsInitialised());
    }

    SUBCASE("Post-condition: createInput makes input available")
    {
        service.createWindow();
        service.createInput();
        CHECK(service.getInput() != nullptr);
    }

    SUBCASE("Post-condition: shutdown can be called more than once")
    {
        service.createWindow();
        service.shutdown();
        service.shutdown();
        CHECK_FALSE(service.isExitRequested());
    }
}
