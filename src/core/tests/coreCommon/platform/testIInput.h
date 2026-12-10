#pragma once

#include "coreCommon/platform/iInput.h"
#include "fakes/scopedFakeLoggerService.h"
#include <doctest/doctest.h>

TEST_CASE_TEMPLATE_DEFINE("IInput contract", Fixture, iinput_contract)
{
    const ScopedFakeLoggerService loggerService = {};

    SUBCASE("Post-condition: a new input reports no keys as pressed")
    {
        Fixture fixture = {};
        CHECK_FALSE(fixture.isKeyPressed(NC::KeyCode::ESCAPE));
    }
}
