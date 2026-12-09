#pragma once

#include "coreCommon/logging/iLogger.h"
#include <doctest/doctest.h>

namespace nc = nebula::core;

TEST_CASE_TEMPLATE_DEFINE("iLogger contract", Fixture, ilogger_contract)
{
    SUBCASE("Post-condition: a new logger defaults to INFO")
    {
        Fixture fixture = Fixture("TestLogger");
        CHECK(fixture.getLevel() == nc::loggingLevel::INFO);
    }

    SUBCASE("Post-condition: setLevel applies every valid level")
    {
        for (int logLevel = nc::loggingLevel::DEBUG;
             logLevel <= nc::loggingLevel::ERROR; logLevel++)
        {
            Fixture fixture = Fixture("TestLogger");
            CAPTURE(logLevel);
            fixture.setLevel(static_cast<nc::loggingLevel>(logLevel));
            CHECK(fixture.getLevel() == logLevel);
        }
    }
}
