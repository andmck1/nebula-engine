#include "coreCommon/platform/glfw/windowGLFW.h"
#include "coreCommon/logging/iLogger.h"
#include "coreCommon/logging/iLoggerService.h"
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

    isInitialised_ = true;
}

WindowGLFW::~WindowGLFW()
{
    shutdown();
}

bool WindowGLFW::getIsInitialised() const
{
    return isInitialised_;
}

NC::ReturnCode WindowGLFW::resize(uint32_t width, uint32_t height)
{
    ILogger *logger =
        ServiceLocator::getService<ILoggerService>()->getConsoleLogger();

    logger->debug(
        std::format("Resizing window to height: {}, width: {}", height, width)
    );
    glfwSetWindowSize(window, height, width);

    const char **description;
    const int errorCode = glfwGetError(description);
    switch (errorCode)
    {
    case GLFW_NOT_INITIALIZED:
        logger->debug("GLFW not initialised, exiting");
        break;
    case GLFW_PLATFORM_ERROR:
        logger->error(std::format("Unknown platform error: {}", *description));
        return NC::ReturnCode::FAILED;
    default:
        logger->error(std::format("Unsupported error: {}", *description));
        return NC::ReturnCode::UNSUPPORTED;
    }
    return NC::ReturnCode::SUCCESS;
}

std::pair<uint32_t, uint32_t> WindowGLFW::getWindowDimensions() const
{
    int width = 0;
    int height = 0;
    glfwGetWindowSize(window, &width, &height);
    auto windowDimensions = std::pair<uint32_t, uint32_t>(height, width);
    return windowDimensions;
}

NC::ReturnCode WindowGLFW::shutdown()
{
    ILogger *logger =
        ServiceLocator::getService<ILoggerService>()->getConsoleLogger();

    if (!window)
    {
        logger->debug("Window doesn't exist, ignoring shutdown request");
        return NC::ReturnCode::SUCCESS;
    }

    if (isInitialised_)
    {
        logger->debug("Destroying GLFW window");
        glfwDestroyWindow(window);

        const char **description;
        const int errorCode = glfwGetError(description);
        switch (errorCode)
        {
        case GLFW_NOT_INITIALIZED:
            logger->debug("GLFW not initialised, exiting");
            break;
        case GLFW_PLATFORM_ERROR:
            logger->error(
                std::format("Unknown platform error: {}", *description)
            );
            return NC::ReturnCode::FAILED;
        default:
            logger->error(std::format("Error not supported: {}", *description));
            return NC::ReturnCode::UNSUPPORTED;
        }
    }
    else
    {
        logger->debug(
            "Window not initialised but window exists, unsupported error"
        );
        return NC::ReturnCode::UNSUPPORTED;
    }

    isInitialised_ = false;
    window = nullptr;
    return NC::ReturnCode::SUCCESS;
}

void WindowGLFW::closeCallback(GLFWwindow *window)
{
    glfwSetWindowShouldClose(window, GLFW_TRUE);
}
NS_NEBULA_CORE_END
