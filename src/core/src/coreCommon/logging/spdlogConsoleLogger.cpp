#include "coreCommon/logging/spdlogConsoleLogger.h"

#include <format>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <unordered_map>

NS_NEBULA_CORE_BEGIN
namespace
{
    const std::unordered_map<loggingLevel, spdlog::level::level_enum>
        spdlogLevelMap = {
            {loggingLevel::DEBUG, spdlog::level::level_enum::debug},
            {loggingLevel::INFO, spdlog::level::level_enum::info},
            {loggingLevel::WARNING, spdlog::level::level_enum::warn},
            {loggingLevel::ERROR, spdlog::level::level_enum::err},
    };
} // namespace

spdlogConsoleLogger::spdlogConsoleLogger(std::string loggerName)
    : loggerName_(loggerName)
{
    std::shared_ptr<spdlog::sinks::stdout_color_sink_mt> consoleSink =
        std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    logger_ = std::make_unique<spdlog::logger>(loggerName_, consoleSink);
    setLevel(level_);
}

void spdlogConsoleLogger::debug(std::string message)
{
    logger_->debug(message);
}

void spdlogConsoleLogger::info(std::string message)
{
    logger_->info(message);
}

void spdlogConsoleLogger::warning(std::string message)
{
    logger_->warn(message);
}

void spdlogConsoleLogger::error(std::string message)
{
    logger_->error(message);
}

loggingLevel spdlogConsoleLogger::getLevel() const
{
    return level_;
}

void spdlogConsoleLogger::setLevel(loggingLevel level)
{
    std::unordered_map<loggingLevel, spdlog::level::level_enum>::const_iterator
        spdlogLevelIterator = spdlogLevelMap.find(level);
    if (spdlogLevelIterator == spdlogLevelMap.end())
    {
        warning(
            std::format(
                "Unable to set log level to: {}", static_cast<int>(level)
            )
        );
        return;
    }
    level_ = level;
    logger_->set_level(spdlogLevelIterator->second);
}
NS_NEBULA_CORE_END
