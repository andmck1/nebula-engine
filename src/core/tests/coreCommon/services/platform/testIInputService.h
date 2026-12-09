#pragma once

#include "coreCommon/services/platform/iInputService.h"
#include <doctest/doctest.h>

namespace NC = Nebula::Core;

TEST_CASE_TEMPLATE_DEFINE(
    "iInputService contract", Fixture, iinputservice_contract
)
{
}
