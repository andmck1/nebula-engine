#include "coreCommon/platform/glfw/inputGLFW.h"
#include "coreCommon/logging/iLoggerService.h"
#include "coreCommon/services/serviceLocator.h"

#include <cassert>

NS_NEBULA_CORE_BEGIN
InputGLFW::InputGLFW()
{
    ILoggerService *const loggerService =
        ServiceLocator::getService<ILoggerService>();
    assert(
        loggerService != nullptr &&
        "Pre-condition: ILoggerService must be registered before InputGLFW"
    );

    instance_ = this;
    loggerService->getConsoleLogger()->debug("Input system initialised");
}

InputGLFW::~InputGLFW()
{
    instance_ = nullptr;
}

bool InputGLFW::isKeyPressed(KeyCode key)
{
    auto key_state_iterator = keyStates_.find(key);
    if (key_state_iterator != keyStates_.end())
        return key_state_iterator->second;
    return false;
}

void InputGLFW::keyCallback(GLFWwindow *, int key, int, int action, int)
{
    if (!instance_)
        return;

    KeyCode pressedKey = static_cast<KeyCode>(key);
    if (action == GLFW_PRESS || action == GLFW_REPEAT)
    {
        instance_->keyStates_[pressedKey] = true;
    }
    else if (action == GLFW_RELEASE)
    {
        instance_->keyStates_[pressedKey] = false;
    }
}
NS_NEBULA_CORE_END
