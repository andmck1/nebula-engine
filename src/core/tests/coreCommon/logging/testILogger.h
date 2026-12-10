#pragma once

#include "coreCommon/logging/iLogger.h"
#include <doctest/doctest.h>

TEST_CASE_TEMPLATE_DEFINE("ILogger contract", Fixture, ilogger_contract)
{
    SUBCASE("Post-condition: a new logger defaults to INFO")
    {
        Fixture fixture = Fixture("TestLogger");
        CHECK(fixture.getLevel() == NC::LoggingLevel::INFO);
    }

    SUBCASE("Post-condition: setLevel applies every valid level")
    {
        for (int logLevel = NC::LoggingLevel::DEBUG;
             logLevel <= NC::LoggingLevel::ERROR; logLevel++)
        {
            Fixture fixture = Fixture("TestLogger");
            CAPTURE(logLevel);
            fixture.setLevel(static_cast<NC::LoggingLevel>(logLevel));
            CHECK(fixture.getLevel() == logLevel);
        }
    }

    SUBCASE("Invariant: logging never changes the level")
    {
        for (int logLevel = NC::LoggingLevel::DEBUG;
             logLevel <= NC::LoggingLevel::ERROR; logLevel++)
        {
            Fixture fixture = Fixture("TestLogger");
            const NC::LoggingLevel expectedLevel =
                static_cast<NC::LoggingLevel>(logLevel);
            CAPTURE(logLevel);
            fixture.setLevel(expectedLevel);

            fixture.debug("invariant check");
            CHECK(fixture.getLevel() == expectedLevel);
            fixture.info("invariant check");
            CHECK(fixture.getLevel() == expectedLevel);
            fixture.warning("invariant check");
            CHECK(fixture.getLevel() == expectedLevel);
            fixture.error("invariant check");
            CHECK(fixture.getLevel() == expectedLevel);
        }
    }
}
