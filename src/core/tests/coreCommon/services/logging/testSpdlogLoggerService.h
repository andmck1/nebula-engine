#pragma once

#include "coreCommon/services/logging/spdlogLoggerService.h"
#include "testILoggerService.h"

namespace NC = Nebula::Core;

TEST_CASE_TEMPLATE_INVOKE(iloggerservice_contract, NC::spdlogLoggerService);
