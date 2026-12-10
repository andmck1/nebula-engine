#pragma once
#include "coreCommon/logging/iLogger.h"

namespace NC = Nebula::Core;

class FakeLogger final : public NC::ILogger
{
    public:
    void debug(std::string) override{};
    void info(std::string) override{};
    void warning(std::string) override{};
    void error(std::string) override{};

    NC::LoggingLevel getLevel() const override
    {
        return level_;
    };

    void setLevel(NC::LoggingLevel logLevel) override
    {
        level_ = logLevel;
    }
};
