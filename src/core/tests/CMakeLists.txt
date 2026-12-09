add_executable(nebula-engine-core-tests testMain.cpp
coreCommon/types/testReturnCodes.cpp
coreCommon/logging/testILogger.cpp
coreCommon/logging/testSpdlogConsoleLogger.cpp
coreCommon/services/testServiceLocator.cpp
coreCommon/services/logging/testILoggerService.cpp
coreCommon/services/logging/testSpdlogLoggerService.cpp
coreCommon/services/platform/testIInputService.cpp
coreCommon/services/platform/testInputGLFW.cpp
coreCommon/services/platform/testIPlatformService.cpp
coreCommon/services/platform/testPlatformLinux.cpp
coreCommon/services/platform/testWindowGLFW.cpp
)

target_include_directories(nebula-engine-core-tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(nebula-engine-core-tests PRIVATE nebula-engine-core doctest::doctest)
