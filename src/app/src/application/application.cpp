#include "application.h"

#include "coreCommon/services/logging/iLoggerService.h"
#include "coreCommon/services/logging/spdlogLoggerService.h"
#include "coreCommon/services/platform/platformLinux.h"
#include "coreCommon/services/serviceLocator.h"

Nebula::Core::ReturnCode application::run(int argc, char *argv[])
{
    processCLI(argc, argv);

    initLogging();
    initPlatform();

    logger_->getConsoleLogger()->info("Started Application");
    while (!platform_->isExitRequested())
    {
        platform_->pollEvents();
    }
    return Nebula::Core::ReturnCode::SUCCESS;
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
    logger_ = std::make_unique<Nebula::Core::spdlogLoggerService>(name_);
    auto *consoleLogger = logger_->getConsoleLogger();
    if (settings_.isDebugEnabled_)
    {
        consoleLogger->setLevel(Nebula::Core::LoggingLevel::DEBUG);
        consoleLogger->debug("Logging level set to DEBUG");
    }
    else
    {
        consoleLogger->setLevel(Nebula::Core::LoggingLevel::INFO);
        consoleLogger->info("Logging level set to INFO");
    }
    Nebula::Core::serviceLocator::setLoggingService(logger_.get());
}

void application::initPlatform()
{
    Nebula::Core::platformConfig config = {
        "Nebula Engine Demo",
        1280,
        720,
    };
    platform_ = std::make_unique<Nebula::Core::platformLinux>(config);
    platform_->createWindow();
    Nebula::Core::serviceLocator::setPlatformService(platform_.get());
    Nebula::Core::serviceLocator::setInputService(platform_->input.get());
}
