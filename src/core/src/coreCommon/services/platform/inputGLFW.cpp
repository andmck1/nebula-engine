#include "coreCommon/services/platform/inputGLFW.h"
#include "coreCommon/services/serviceLocator.h"

NS_NEBULA_CORE_BEGIN
inputGLFW::inputGLFW()
{
    // TODO - should input be a service?
    instance_ = this;
    serviceLocator::getLoggingService()->getConsoleLogger()->debug(
        "Input system initialised"
    );
}

inputGLFW::~inputGLFW()
{
}

bool inputGLFW::isKeyPressed(KeyCode keyCode)
{
    auto key_state_iterator = keyStates_.find(static_cast<KeyCode>(keyCode));
    if (key_state_iterator != keyStates_.end())
        return key_state_iterator->second;
    return false;
}

void inputGLFW::keyCallback(GLFWwindow *, int key, int, int action, int)
{
    // TODO - throw up, required as this function static...maybe if this
    // static service then this works better?
    if (!instance_)
        return;

    KeyCode keyCode = static_cast<KeyCode>(key);
    if (action == GLFW_PRESS || action == GLFW_REPEAT)
    {
        instance_->keyStates_[keyCode] = true;
    }
    else if (action == GLFW_RELEASE)
    {
        instance_->keyStates_[keyCode] = false;
    }
}
NS_NEBULA_CORE_END
