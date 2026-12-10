#pragma once

#include "coreCommon/logging/spdlog/spdlogLoggerService.h"
#include "coreCommon/logging/testILoggerService.h"

TEST_CASE_TEMPLATE_INVOKE(iloggerservice_contract, NC::SpdlogLoggerService);
