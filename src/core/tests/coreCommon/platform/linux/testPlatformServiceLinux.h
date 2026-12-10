#pragma once

#include "coreCommon/platform/glfw/inputGLFW.h"
#include "coreCommon/platform/linux/platformServiceLinux.h"
#include "fakes/scopedFakeLoggerService.h"
#include "coreCommon/platform/testIPlatformService.h"

TEST_CASE_TEMPLATE_INVOKE(iplatformservice_contract, NC::PlatformLinux);

TEST_CASE("PlatformLinux contract")
{
    const ScopedFakeLoggerService loggerService = {};

    NC::PlatformLinux platform = NC::PlatformLinux({});
    platform.createWindow();
    platform.createInput();

    SUBCASE("Post-condition: pressing escape requests exit")
    {
        NC::InputGLFW::keyCallback(
            nullptr, static_cast<int>(NC::KeyCode::ESCAPE), 0, GLFW_PRESS, 0
        );
        CHECK(platform.isExitRequested());
    }
}
