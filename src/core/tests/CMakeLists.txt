add_executable(nebula-engine-core-tests testMain.cpp
coreCommon/logging/testILogger.cpp
coreCommon/logging/spdlog/testSpdlogConsoleLogger.cpp
coreCommon/services/testServiceLocator.cpp
coreCommon/logging/testILoggerService.cpp
coreCommon/logging/spdlog/testSpdlogLoggerService.cpp
coreCommon/platform/testIInput.cpp
coreCommon/platform/glfw/testInputGLFW.cpp
coreCommon/platform/testIPlatformService.cpp
coreCommon/platform/linux/testPlatformServiceLinux.cpp
coreCommon/platform/testIWindow.cpp
coreCommon/platform/glfw/testWindowGLFW.cpp
)

target_include_directories(nebula-engine-core-tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(nebula-engine-core-tests PRIVATE nebula-engine-core doctest::doctest)
