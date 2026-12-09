#pragma once

#include "namespaces.h"
#include <string>

NS_NEBULA_CORE_BEGIN
enum loggingLevel
{
    DEBUG,
    INFO,
    WARNING,
    ERROR,
};

class iLogger
{
    public:
    virtual ~iLogger() = default;

    virtual void debug(std::string message) = 0;
    virtual void info(std::string message) = 0;
    virtual void warning(std::string message) = 0;
    virtual void error(std::string message) = 0;

    virtual loggingLevel getLevel() const = 0;
    virtual void setLevel(loggingLevel level) = 0;

    protected:
    loggingLevel level_ = loggingLevel::INFO;
};
NS_NEBULA_CORE_END
