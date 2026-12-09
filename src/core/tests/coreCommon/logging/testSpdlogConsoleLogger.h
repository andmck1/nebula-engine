#pragma once

#include "coreCommon/logging/spdlogConsoleLogger.h"
#include "testILogger.h"

namespace nc = nebula::core;

TEST_CASE_TEMPLATE_INVOKE(ilogger_contract, nc::spdlogConsoleLogger);
