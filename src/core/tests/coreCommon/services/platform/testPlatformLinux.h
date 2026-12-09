#pragma once

#include "coreCommon/services/platform/platformLinux.h"
#include "testIPlatformService.h"

namespace nc = nebula::core;

TEST_CASE_TEMPLATE_INVOKE(iplatformservice_contract, nc::platformLinux);

TEST_CASE("platformLinux contract")
{
    // Pre-conditions
    // TODO

    // Post-conditions
    // TODO

    // Invariants
    // TODO
}
