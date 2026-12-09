#pragma once

#include "coreCommon/services/platform/linux.h"
#include "testIPlatformService.h"

namespace NC = Nebula::Core;

TEST_CASE_TEMPLATE_INVOKE(iplatformservice_contract, NC::platformLinux);

TEST_CASE("platformLinux contract")
{
    // Pre-conditions
    // TODO

    // Post-conditions
    // TODO

    // Invariants
    // TODO
}
