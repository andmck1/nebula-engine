#pragma once
#include "namespaces.h"
#include <cstdint>

NS_NEBULA_CORE_BEGIN
enum class keyCode : int32_t
{
    escape = 256,
};

class iInputService
{
    public:
    virtual ~iInputService() = default;

    virtual bool isKeyPressed(keyCode key) = 0;
};
NS_NEBULA_CORE_END
