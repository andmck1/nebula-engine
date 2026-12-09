#pragma once

#include "coreCommon/services/platform/iInputService.h"
#include "coreCommon/services/platform/iPlatformService.h"
#include "coreCommon/services/platform/windowGLFW.h"
#include "namespaces.h"

#include <memory>
#include <string>

NS_NEBULA_CORE_BEGIN
struct platformConfig
{
    std::string window_title = "Nebula Engine";
    uint32_t window_width = 1280;
    uint32_t window_height = 720;
};

class platformLinux : public iPlatformService
{
    public:
    platformLinux(const platformConfig config);
    ~platformLinux();

    void createWindow() override;
    void pollEvents() override;
    void shutdown() override;
    bool isExitRequested() override;
    std::unique_ptr<iInputService> input;

    private:
    platformConfig config_;
    std::unique_ptr<windowGLFW> window_;
    // TODO - no way to check this through glfw?
    bool isGLFWInitialised;
};
NS_NEBULA_CORE_END
