#pragma once

#include "coreCommon/platform/iInput.h"
#include "coreCommon/platform/iWindow.h"

#include <cstdint>
#include <utility>

class FakeInput final : public NC::IInput
{
    public:
    bool isKeyPressed(NC::KeyCode) override
    {
        return false;
    }
};

class FakeWindow final : public NC::IWindow
{
    public:
    bool getIsInitialised() const override
    {
        return isInitialised_;
    }

    NC::ReturnCode shutdown() override
    {
        isInitialised_ = false;
        return NC::ReturnCode::SUCCESS;
    }

    NC::ReturnCode resize(const uint32_t height, const uint32_t width) override
    {
        width_ = width;
        height_ = height;
        return NC::ReturnCode::SUCCESS;
    }

    std::pair<uint32_t, uint32_t> getWindowDimensions() const override
    {
        return std::pair<uint32_t, uint32_t>(width_, height_);
    }

    private:
    bool isInitialised_ = true;
    uint32_t height_ = 720;
    uint32_t width_ = 1280;
};
