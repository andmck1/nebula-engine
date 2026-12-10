#pragma once

#include "coreCommon/platform/iWindow.h"
#include "coreCommon/types/returnCodes.h"
#include "namespaces.h"
#include <GLFW/glfw3.h>

NS_NEBULA_CORE_BEGIN
class WindowGLFW final : public IWindow
{
    public:
    WindowGLFW(uint32_t width, uint32_t height, const char *title);
    ~WindowGLFW();

    NC::ReturnCode shutdown() override;
    NC::ReturnCode resize(uint32_t width, uint32_t height) override;

    bool getIsInitialised() const override;
    virtual std::pair<uint32_t, uint32_t> getWindowDimensions() const override;

    GLFWwindow *window;

    private:
    static void closeCallback(GLFWwindow *);
    bool isInitialised_ = false;
};
NS_NEBULA_CORE_END
