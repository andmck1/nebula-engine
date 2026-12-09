#pragma once

#include "coreCommon/logging/iLogger.h"
#include <doctest/doctest.h>

namespace nc = Nebula::Core;

TEST_CASE_TEMPLATE_DEFINE("ILogger contract", Fixture, ilogger_contract)
{
    SUBCASE("Post-condition: a new logger defaults to INFO")
    {
        Fixture fixture = Fixture("TestLogger");
        CHECK(fixture.getLevel() == nc::LoggingLevel::INFO);
    }

    SUBCASE("Post-condition: setLevel applies every valid level")
    {
        for (int logLevel = nc::LoggingLevel::DEBUG;
             logLevel <= nc::LoggingLevel::ERROR; logLevel++)
        {
            Fixture fixture = Fixture("TestLogger");
            CAPTURE(logLevel);
            fixture.setLevel(static_cast<nc::LoggingLevel>(logLevel));
            CHECK(fixture.getLevel() == logLevel);
        }
    }
}
