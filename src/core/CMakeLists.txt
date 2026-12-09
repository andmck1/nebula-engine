add_library(
    nebula-engine-core
    STATIC
    src/coreCommon/types/returnCodes.cpp
    src/coreCommon/logging/iLogger.cpp
    src/coreCommon/logging/spdlogConsoleLogger.cpp
    src/coreCommon/services/serviceLocator.cpp
    src/coreCommon/services/logging/iLoggerService.cpp
    src/coreCommon/services/logging/spdlogLoggerService.cpp
    src/coreCommon/services/platform/iPlatformService.cpp
    src/coreCommon/services/platform/platformLinux.cpp
    src/coreCommon/services/platform/windowGLFW.cpp
    src/coreCommon/services/platform/iInputService.cpp
    src/coreCommon/services/platform/inputGLFW.cpp
)

# make the src directory of this library public (eg. can include with coreCommon/)
target_include_directories(nebula-engine-core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# needs to public here for some reason
target_link_libraries(nebula-engine-core PUBLIC spdlog::spdlog glfw)

if(NEBULA_BUILD_TESTS)
    add_subdirectory(tests)
endif()

