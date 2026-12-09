#include "coreCommon/services/platform/windowGLFW.h"
#include "coreCommon/services/serviceLocator.h"
#include <format>

NS_NEBULA_CORE_BEGIN
windowGLFW::windowGLFW(uint32_t width, uint32_t height, const char *title)
{
    serviceLocator::getLoggingService()->getConsoleLogger()->debug(
        std::format("Creating GLFW window: {}x{} '{}'", width, height, title)
    );
    window = glfwCreateWindow(
        static_cast<int>(width), static_cast<int>(height), title, nullptr,
        nullptr
    );
    if (!window)
    {
        serviceLocator::getLoggingService()->getConsoleLogger()->error(
            "Failed to create window"
        );
        return;
    }

    serviceLocator::getLoggingService()->getConsoleLogger()->debug(
        "GLFW window created"
    );
    glfwSetWindowCloseCallback(window, closeCallback);
    glfwMakeContextCurrent(window);
}

windowGLFW::~windowGLFW()
{
    shutdown();
}

const bool windowGLFW::isInitialised()
{
    return !(window == nullptr);
}

void windowGLFW::shutdown()
{
    if (window)
    {
        serviceLocator::getLoggingService()->getConsoleLogger()->debug(
            "Destroying GLFW window"
        );
        glfwDestroyWindow(window);
        window = nullptr;
    }
}

void windowGLFW::closeCallback(GLFWwindow *window)
{
    glfwSetWindowShouldClose(window, GLFW_TRUE);
}
NS_NEBULA_CORE_END
