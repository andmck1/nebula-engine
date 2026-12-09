#include "coreCommon/services/platform/windowGLFW.h"
#include "coreCommon/services/serviceLocator.h"
#include <format>

NS_NEBULA_CORE_BEGIN
WindowGLFW::WindowGLFW(uint32_t width, uint32_t height, const char *title)
{
    ServiceLocator::getLoggingService()->getConsoleLogger()->debug(
        std::format("Creating GLFW window: {}x{} '{}'", width, height, title)
    );
    window = glfwCreateWindow(
        static_cast<int>(width), static_cast<int>(height), title, nullptr,
        nullptr
    );
    if (!window)
    {
        ServiceLocator::getLoggingService()->getConsoleLogger()->error(
            "Failed to create window"
        );
        return;
    }

    ServiceLocator::getLoggingService()->getConsoleLogger()->debug(
        "GLFW window created"
    );
    glfwSetWindowCloseCallback(window, closeCallback);
    glfwMakeContextCurrent(window);
}

WindowGLFW::~WindowGLFW()
{
    shutdown();
}

const bool WindowGLFW::isInitialised()
{
    return !(window == nullptr);
}

void WindowGLFW::shutdown()
{
    if (window)
    {
        ServiceLocator::getLoggingService()->getConsoleLogger()->debug(
            "Destroying GLFW window"
        );
        glfwDestroyWindow(window);
        window = nullptr;
    }
}

void WindowGLFW::closeCallback(GLFWwindow *window)
{
    glfwSetWindowShouldClose(window, GLFW_TRUE);
}
NS_NEBULA_CORE_END
