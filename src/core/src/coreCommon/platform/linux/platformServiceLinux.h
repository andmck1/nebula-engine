#pragma once

#include "coreCommon/platform/iPlatformService.h"
#include "coreCommon/platform/glfw/inputGLFW.h"
#include "coreCommon/platform/glfw/windowGLFW.h"
#include "namespaces.h"

#include <memory>
#include <string>

NS_NEBULA_CORE_BEGIN
struct PlatformConfig
{
    std::string window_title = "Nebula Engine";
    uint32_t window_width = 1280;
    uint32_t window_height = 720;
};

class PlatformLinux final : public IPlatformService
{
    public:
    PlatformLinux(const PlatformConfig config);
    ~PlatformLinux();

    void createWindow() override;
    void createInput() override;
    void pollEvents() override;
    void shutdown() override;
    bool isExitRequested() override;

    IWindow *getWindow() const override;
    IInput *getInput() const override;

    private:
    PlatformConfig config_;
    std::unique_ptr<WindowGLFW> window_;
    std::unique_ptr<InputGLFW> input_;
    bool isGLFWInitialised_ = false;
};
NS_NEBULA_CORE_END
