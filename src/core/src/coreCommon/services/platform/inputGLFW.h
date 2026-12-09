#pragma once

#include "GLFW/glfw3.h"
#include "coreCommon/services/platform/iInputService.h"
#include "namespaces.h"
#include <unordered_map>

NS_NEBULA_CORE_BEGIN
class inputGLFW : public iInputService
{
    public:
    inputGLFW();
    ~inputGLFW();

    bool isKeyPressed(keyCode key) override;
    static void keyCallback(
        GLFWwindow *window, int key, int scanecode, int action, int mods
    );

    private:
    static inline inputGLFW *instance_;
    std::unordered_map<keyCode, bool> keyStates_ = {};
};
NS_NEBULA_CORE_END
