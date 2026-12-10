#pragma once

#include "coreCommon/platform/iWindow.h"
#include "fakes/scopedFakeLoggerService.h"
#include <doctest/doctest.h>

#include <cstdint>

// Not invoked yet: WindowGLFW is being rewritten. Once it is ready, add
// TEST_CASE_TEMPLATE_INVOKE(iwindow_contract, NC::WindowGLFW);
// to testWindowGLFW.h.
TEST_CASE_TEMPLATE_DEFINE("IWindow contract", Fixture, iwindow_contract)
{
    const ScopedFakeLoggerService loggerService = {};

    SUBCASE("Post-condition: resize applies the requested height and width")
    {
        constexpr uint32_t newHeight = 480;
        constexpr uint32_t newWidth = 640;

        Fixture fixture = Fixture(1280, 720, "TestWindow");
        REQUIRE(fixture.resize(newHeight, newWidth) == NC::ReturnCode::SUCCESS);
        CHECK(fixture.getHeight() == newHeight);
        CHECK(fixture.getWidth() == newWidth);
    }
}
