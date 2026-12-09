#pragma once

#include "coreCommon/services/logging/spdlogLoggerService.h"
#include "testILoggerService.h"

namespace nc = Nebula::Core;

TEST_CASE_TEMPLATE_INVOKE(iloggerservice_contract, nc::SpdlogLoggerService);
