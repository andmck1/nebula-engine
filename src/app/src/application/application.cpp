#include "application.h"

#include "coreCommon/logging/iLoggerService.h"
#include "coreCommon/logging/spdlog/spdlogLoggerService.h"
#include "coreCommon/platform/linux/platformServiceLinux.h"
#include "coreCommon/services/serviceLocator.h"

Nebula::Core::ReturnCode Application::run(int argc, char *argv[])
{
    processCLI(argc, argv);

    initLogging();
    initPlatform();

    loggerService_->getConsoleLogger()->info("Started Application");
    while (!platformService_->isExitRequested())
    {
        platformService_->pollEvents();
    }
    return Nebula::Core::ReturnCode::SUCCESS;
}

void Application::processCLI(int argc, char *argv[])
{
    CLI::App cli(name_);
    argv = cli.ensure_utf8(argv);

    cli.add_flag("--debug", settings_.isDebugEnabled_);

    cli.parse(argc, argv);
}

void Application::initLogging()
{
    loggerService_ = std::make_unique<Nebula::Core::SpdlogLoggerService>(name_);
    auto *consoleLogger = loggerService_->getConsoleLogger();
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
    Nebula::Core::ServiceLocator::setService<NC::ILoggerService>(
        loggerService_.get()
    );
}

void Application::initPlatform()
{
    Nebula::Core::PlatformConfig config = {
        "Nebula Engine Demo",
        1280,
        720,
    };
    platformService_ = std::make_unique<Nebula::Core::PlatformLinux>(config);
    platformService_->createWindow();
    platformService_->createInput();
    Nebula::Core::ServiceLocator::setService<NC::IPlatformService>(
        platformService_.get()
    );
}
