#include "application.h"

#include "coreCommon/services/logging/iLoggerService.h"
#include "coreCommon/services/logging/spdlogLoggerService.h"
#include "coreCommon/services/platform/platformLinux.h"
#include "coreCommon/services/serviceLocator.h"

nebula::core::returnCode application::run(int argc, char *argv[])
{
    processCLI(argc, argv);

    initLogging();
    initPlatform();

    logger_->getConsoleLogger()->info("Started Application");
    while (!platform_->isExitRequested())
    {
        platform_->pollEvents();
    }
    return nebula::core::returnCode::SUCCESS;
}

void application::processCLI(int argc, char *argv[])
{
    CLI::App cli(name_);
    argv = cli.ensure_utf8(argv);

    cli.add_flag("--debug", settings_.isDebugEnabled_);

    cli.parse(argc, argv);
}

void application::initLogging()
{
    logger_ = std::make_unique<nebula::core::spdlogLoggerService>(name_);
    auto *consoleLogger = logger_->getConsoleLogger();
    if (settings_.isDebugEnabled_)
    {
        consoleLogger->setLevel(nebula::core::loggingLevel::DEBUG);
        consoleLogger->debug("Logging level set to DEBUG");
    }
    else
    {
        consoleLogger->setLevel(nebula::core::loggingLevel::INFO);
        consoleLogger->info("Logging level set to INFO");
    }
    nebula::core::serviceLocator::setLoggingService(logger_.get());
}

void application::initPlatform()
{
    nebula::core::platformConfig config = {
        "Nebula Engine Demo",
        1280,
        720,
    };
    platform_ = std::make_unique<nebula::core::platformLinux>(config);
    platform_->createWindow();
    nebula::core::serviceLocator::setPlatformService(platform_.get());
    nebula::core::serviceLocator::setInputService(platform_->input.get());
}
