#pragma once

#include "coreCommon/logging/spdlog/spdlogConsoleLogger.h"
#include "coreCommon/logging/testILogger.h"

TEST_CASE_TEMPLATE_INVOKE(ilogger_contract, NC::SpdlogConsoleLogger);
