#pragma once

#include "coreCommon/services/logging/spdlogLoggerService.h"
#include "testILoggerService.h"

namespace nc = nebula::core;

TEST_CASE_TEMPLATE_INVOKE(iloggerservice_contract, nc::spdlogLoggerService);
