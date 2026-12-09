#pragma once

#include "coreCommon/logging/spdlogConsoleLogger.h"
#include "testILogger.h"

namespace NC = Nebula::Core;

TEST_CASE_TEMPLATE_INVOKE(ilogger_contract, NC::spdlogConsoleLogger);
