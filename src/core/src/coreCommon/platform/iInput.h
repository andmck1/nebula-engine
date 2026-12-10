#pragma once
#include "namespaces.h"
#include <cstdint>

NS_NEBULA_CORE_BEGIN
enum class KeyCode : int32_t
{
    ESCAPE = 256,
};

class IInput
{
    public:
    virtual ~IInput() = default;

    virtual bool isKeyPressed(KeyCode key) = 0;
};
NS_NEBULA_CORE_END
