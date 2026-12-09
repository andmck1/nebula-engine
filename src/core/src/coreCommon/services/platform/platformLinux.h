#pragma once

#include "coreCommon/services/platform/iInputService.h"
#include "coreCommon/services/platform/iPlatformService.h"
#include "coreCommon/services/platform/windowGLFW.h"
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
    void pollEvents() override;
    void shutdown() override;
    bool isExitRequested() override;
    std::unique_ptr<IInputService> input;

    private:
    PlatformConfig config_;
    std::unique_ptr<WindowGLFW> window_;
    // TODO - no way to check this through glfw?
    bool isGLFWInitialised;
};
NS_NEBULA_CORE_END
