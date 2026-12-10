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

    try
    {
        glfwMakeContextCurrent(window);
    }
    catch (int errorCode)
    {
        switch (errorCode)
        {
        case GLFW_NO_WINDOW_CONTEXT:
            logger->debug("No window context");
            break;
        case GLFW_NOT_INITIALIZED:
            logger->debug("GLFW not initialised");
            break;
        case GLFW_PLATFORM_ERROR:
            logger->debug("Unknown platform error");
            break;
        }
    }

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

NC::ReturnCode WindowGLFW::resize(uint32_t height, uint32_t width)
{
}

uint32_t WindowGLFW::getHeight() const
{
}

uint32_t WindowGLFW::getWidth() const
{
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
        try
        {
            glfwDestroyWindow(window);
        }
        catch (int errorCode)
        {
            switch (errorCode)
            {
            case GLFW_NOT_INITIALIZED:
                logger->debug("GLFW not initialised, exiting");
                break;
            case GLFW_PLATFORM_ERROR:
                logger->debug("Unknown platform error");
                return NC::ReturnCode::FAILED;
            default:
                logger->error(std::format("Error not supported {}", errorCode));
                return NC::ReturnCode::FAILED;
            }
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
