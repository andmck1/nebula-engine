#pragma once
#include "coreCommon/services/iService.h"
#include "namespaces.h"
#include <cstdint>

NS_NEBULA_CORE_BEGIN
enum class KeyCode : int32_t
{
    escape = 256,
};

class IInputService : public IService
{
    public:
    virtual ~IInputService() = default;

    virtual bool isKeyPressed(KeyCode key) = 0;
};
NS_NEBULA_CORE_END
