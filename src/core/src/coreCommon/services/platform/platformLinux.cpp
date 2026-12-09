#include "coreCommon/services/platform/platformLinux.h"
#include "coreCommon/services/platform/inputGLFW.h"
#include "coreCommon/services/serviceLocator.h"

#include <GLFW/glfw3.h>

NS_NEBULA_CORE_BEGIN
platformLinux::platformLinux(const platformConfig config)
{
    config_ = config;
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);

    if (glfwInit())
    {
        isGLFWInitialised = true;
        serviceLocator::getLoggingService()->getConsoleLogger()->debug(
            "GLFW initialised successfully"
        );
        return;
    }
    serviceLocator::getLoggingService()->getConsoleLogger()->error(
        "GLFW failed to initialise"
    );
}

platformLinux::~platformLinux()
{
    shutdown();
}

void platformLinux::createWindow()
{
    if (!isGLFWInitialised)
    {
        serviceLocator::getLoggingService()->getConsoleLogger()->error(
            "Platform not initialised"
        );
        return;
    }

    glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    window_ = std::make_unique<windowGLFW>(
        config_.window_width, config_.window_height,
        config_.window_title.c_str()
    );

    if (!window_->isInitialised())
    {
        serviceLocator::getLoggingService()->getConsoleLogger()->error(
            "Window creation failed"
        );
        return;
    }
    input = std::make_unique<inputGLFW>();
    glfwSetKeyCallback(window_->window, inputGLFW::keyCallback);

    glfwShowWindow(window_->window);
    serviceLocator::getLoggingService()->getConsoleLogger()->debug(
        "Window created and shown"
    );
}

void platformLinux::pollEvents()
{
    glfwPollEvents();
}

void platformLinux::shutdown()
{
    serviceLocator::getLoggingService()->getConsoleLogger()->debug(
        "Platform shutting down"
    );
    if (window_)
        window_->shutdown();
    glfwTerminate();
    serviceLocator::getLoggingService()->getConsoleLogger()->debug(
        "Platform shut down complete"
    );
}

bool platformLinux::isExitRequested()
{
    if (glfwWindowShouldClose(window_->window))
        return true;
    if (input->isKeyPressed(KeyCode::Escape))
        return true;
    return false;
}
NS_NEBULA_CORE_END
