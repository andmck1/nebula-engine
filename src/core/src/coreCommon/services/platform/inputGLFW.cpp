#include "coreCommon/services/platform/inputGLFW.h"
#include "coreCommon/services/logging/iLoggerService.h"
#include "coreCommon/services/serviceLocator.h"

NS_NEBULA_CORE_BEGIN
InputGLFW::InputGLFW()
{
    // TODO - should input be a service?
    instance_ = this;
    ServiceLocator::getService<ILoggerService>()->getConsoleLogger()->debug(
        "Input system initialised"
    );
}

InputGLFW::~InputGLFW()
{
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
    // TODO - throw up, required as this function static...maybe if this
    // static service then this works better?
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
