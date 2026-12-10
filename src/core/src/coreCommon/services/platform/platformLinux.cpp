#include "coreCommon/services/platform/platformLinux.h"
#include "coreCommon/logging/iLogger.h"
#include "coreCommon/services/logging/iLoggerService.h"
#include "coreCommon/services/platform/inputGLFW.h"
#include "coreCommon/services/serviceLocator.h"

#include <GLFW/glfw3.h>

NS_NEBULA_CORE_BEGIN
PlatformLinux::PlatformLinux(const PlatformConfig config)
{
    ILogger *logger =
        ServiceLocator::getService<ILoggerService>()->getConsoleLogger();

    config_ = config;
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);

    if (glfwInit())
    {
        isGLFWInitialised = true;
        logger->debug("GLFW initialised successfully");
        return;
    }
    logger->error("GLFW failed to initialise");
}

PlatformLinux::~PlatformLinux()
{
    shutdown();
}

void PlatformLinux::createWindow()
{
    ILogger *logger =
        ServiceLocator::getService<ILoggerService>()->getConsoleLogger();

    if (!isGLFWInitialised)
    {
        logger->error("Platform not initialised");
        return;
    }

    glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    window_ = std::make_unique<WindowGLFW>(
        config_.window_width, config_.window_height,
        config_.window_title.c_str()
    );

    if (!window_->isInitialised())
    {
        logger->error("Window creation failed");
        return;
    }
    input = std::make_unique<InputGLFW>();
    glfwSetKeyCallback(window_->window, InputGLFW::keyCallback);

    glfwShowWindow(window_->window);
    logger->debug("Window created and shown");
}

void PlatformLinux::pollEvents()
{
    glfwPollEvents();
}

void PlatformLinux::shutdown()
{
    ILogger *logger =
        ServiceLocator::getService<ILoggerService>()->getConsoleLogger();

    logger->debug("Platform shutting down");
    if (window_)
        window_->shutdown();
    glfwTerminate();
    logger->debug("Platform shut down complete");
}

bool PlatformLinux::isExitRequested()
{
    if (glfwWindowShouldClose(window_->window))
        return true;
    if (input->isKeyPressed(KeyCode::escape))
        return true;
    return false;
}
NS_NEBULA_CORE_END
