#pragma once

#include "coreCommon/services/platform/platformLinux.h"
#include "testIPlatformService.h"

namespace nc = Nebula::Core;

TEST_CASE_TEMPLATE_INVOKE(iplatformservice_contract, nc::PlatformLinux);

TEST_CASE("PlatformLinux contract")
{
    // Pre-conditions
    // TODO

    // Post-conditions
    // TODO

    // Invariants
    // TODO
}
