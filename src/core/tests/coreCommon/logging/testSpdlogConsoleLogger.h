#pragma once

#include "coreCommon/logging/spdlogConsoleLogger.h"
#include "testILogger.h"

namespace nc = Nebula::Core;

TEST_CASE_TEMPLATE_INVOKE(ilogger_contract, nc::SpdlogConsoleLogger);
