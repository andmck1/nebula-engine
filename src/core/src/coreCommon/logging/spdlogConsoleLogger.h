#pragma once

#include "coreCommon/logging/iLogger.h"
#include "namespaces.h"

#include <memory>
#include <spdlog/spdlog.h>
#include <string>

NS_NEBULA_CORE_BEGIN
class spdlogConsoleLogger final : public iLogger
{
    public:
    explicit spdlogConsoleLogger(std::string loggerName);

    void debug(std::string message) override;
    void info(std::string message) override;
    void warning(std::string message) override;
    void error(std::string message) override;

    LoggingLevel getLevel() const override;
    void setLevel(LoggingLevel level) override;

    private:
    std::string loggerName_;
    std::unique_ptr<spdlog::logger> logger_;
};
NS_NEBULA_CORE_END
