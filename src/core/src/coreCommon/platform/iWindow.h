#pragma once

#include "coreCommon/types/returnCodes.h"
#include <cstdint>

NS_NEBULA_CORE_BEGIN
class IWindow
{
    public:
    virtual ~IWindow() = default;

    virtual bool getIsInitialised() const = 0;
    virtual NC::ReturnCode shutdown() = 0;
    virtual NC::ReturnCode resize(uint32_t height, uint32_t width) = 0;

    virtual uint32_t getHeight() const = 0;
    virtual uint32_t getWidth() const = 0;
};
NS_NEBULA_CORE_END
