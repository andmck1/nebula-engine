#include "coreCommon/platform/linux/platformServiceLinux.h"
#include "coreCommon/logging/iLogger.h"
#include "coreCommon/logging/iLoggerService.h"
#include "coreCommon/platform/glfw/inputGLFW.h"
#include "coreCommon/services/serviceLocator.h"

#include <GLFW/glfw3.h>
#include <cassert>

NS_NEBULA_CORE_BEGIN
PlatformLinux::PlatformLinux(const PlatformConfig config)
{
    ILogger *logger =
        ServiceLocator::getService<ILoggerService>()->getConsoleLogger();

    config_ = config;
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);

    if (glfwInit())
    {
        isGLFWInitialised_ = true;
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

    if (!isGLFWInitialised_)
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

    if (!window_->getIsInitialised())
    {
        logger->error("Window creation failed");
        return;
    }

    glfwShowWindow(window_->window);
    logger->debug("Window created and shown");
}

void PlatformLinux::createInput()
{
    assert(
        window_ != nullptr && window_->getIsInitialised() &&
        "Pre-condition: createWindow must succeed before createInput"
    );

    input_ = std::make_unique<InputGLFW>();
    glfwSetKeyCallback(window_->window, InputGLFW::keyCallback);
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
    if (window_)
        if (glfwWindowShouldClose(window_->window))
            return true;
    if (input_)
        if (input_->isKeyPressed(KeyCode::ESCAPE))
            return true;
    return false;
}

IWindow *PlatformLinux::getWindow() const
{
    return window_.get();
}

IInput *PlatformLinux::getInput() const
{
    return input_.get();
}
NS_NEBULA_CORE_END
