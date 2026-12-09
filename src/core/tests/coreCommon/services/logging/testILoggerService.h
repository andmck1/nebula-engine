#pragma once

#include <doctest/doctest.h>

TEST_CASE_TEMPLATE_DEFINE(
    "ILoggerService contract", Fixture, iloggerservice_contract
)
{
    SUBCASE("Post-condition: console logger is not null on service creation")
    {
        Fixture fixture = Fixture("TestLogger");
        CHECK(fixture.getConsoleLogger() != nullptr);
    }
}
