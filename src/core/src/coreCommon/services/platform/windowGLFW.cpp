#include "coreCommon/services/platform/windowGLFW.h"
#include "coreCommon/logging/iLogger.h"
#include "coreCommon/services/logging/iLoggerService.h"
#include "coreCommon/services/serviceLocator.h"
#include <format>

NS_NEBULA_CORE_BEGIN
WindowGLFW::WindowGLFW(uint32_t width, uint32_t height, const char *title)
{
    ILogger *logger =
        ServiceLocator::getService<ILoggerService>()->getConsoleLogger();

    logger->debug(
        std::format("Creating GLFW window: {}x{} '{}'", width, height, title)
    );
    window = glfwCreateWindow(
        static_cast<int>(width), static_cast<int>(height), title, nullptr,
        nullptr
    );
    if (!window)
    {
        logger->error("Failed to create window");
        return;
    }

    logger->debug("GLFW window created");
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
    ILogger *logger =
        ServiceLocator::getService<ILoggerService>()->getConsoleLogger();

    if (window)
    {
        logger->debug("Destroying GLFW window");
        glfwDestroyWindow(window);
        window = nullptr;
    }
}

void WindowGLFW::closeCallback(GLFWwindow *window)
{
    glfwSetWindowShouldClose(window, GLFW_TRUE);
}
NS_NEBULA_CORE_END
