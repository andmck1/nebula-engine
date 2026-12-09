#pragma once

#include "coreCommon/services/platform/iInputService.h"
#include <doctest/doctest.h>

namespace nc = Nebula::Core;

TEST_CASE_TEMPLATE_DEFINE(
    "IInputService contract", Fixture, iinputservice_contract
)
{
}
