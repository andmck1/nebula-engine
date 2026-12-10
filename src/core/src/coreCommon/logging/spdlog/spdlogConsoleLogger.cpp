#include "coreCommon/logging/spdlog/spdlogConsoleLogger.h"

#include <format>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <unordered_map>

NS_NEBULA_CORE_BEGIN
namespace
{
    const std::unordered_map<LoggingLevel, spdlog::level::level_enum>
        spdlogLevelMap = {
            {LoggingLevel::DEBUG, spdlog::level::level_enum::debug},
            {LoggingLevel::INFO, spdlog::level::level_enum::info},
            {LoggingLevel::WARNING, spdlog::level::level_enum::warn},
            {LoggingLevel::ERROR, spdlog::level::level_enum::err},
    };
} // namespace

SpdlogConsoleLogger::SpdlogConsoleLogger(std::string loggerName)
    : loggerName_(loggerName)
{
    std::shared_ptr<spdlog::sinks::stdout_color_sink_mt> consoleSink =
        std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    logger_ = std::make_unique<spdlog::logger>(loggerName_, consoleSink);
    setLevel(level_);
}

void SpdlogConsoleLogger::debug(std::string message)
{
    logger_->debug(message);
}

void SpdlogConsoleLogger::info(std::string message)
{
    logger_->info(message);
}

void SpdlogConsoleLogger::warning(std::string message)
{
    logger_->warn(message);
}

void SpdlogConsoleLogger::error(std::string message)
{
    logger_->error(message);
}

LoggingLevel SpdlogConsoleLogger::getLevel() const
{
    return level_;
}

void SpdlogConsoleLogger::setLevel(LoggingLevel level)
{
    std::unordered_map<LoggingLevel, spdlog::level::level_enum>::const_iterator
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
