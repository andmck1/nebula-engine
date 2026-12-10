add_library(
    nebula-engine-core
    STATIC
    src/coreCommon/types/returnCodes.cpp
    src/coreCommon/logging/iLogger.cpp
    src/coreCommon/logging/spdlog/spdlogConsoleLogger.cpp
    src/coreCommon/services/serviceLocator.cpp
    src/coreCommon/logging/iLoggerService.cpp
    src/coreCommon/logging/spdlog/spdlogLoggerService.cpp
    src/coreCommon/platform/iPlatformService.cpp
    src/coreCommon/platform/linux/platformServiceLinux.cpp
    src/coreCommon/platform/iWindow.cpp
    src/coreCommon/platform/glfw/windowGLFW.cpp
    src/coreCommon/platform/iInput.cpp
    src/coreCommon/platform/glfw/inputGLFW.cpp
)

# make the src directory of this library public (eg. can include with coreCommon/)
target_include_directories(nebula-engine-core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# needs to public here for some reason
target_link_libraries(nebula-engine-core PUBLIC spdlog::spdlog glfw)

if(NEBULA_BUILD_TESTS)
    add_subdirectory(tests)
endif()

