#pragma once

#include "coreCommon/platform/glfw/inputGLFW.h"
#include "fakes/scopedFakeLoggerService.h"
#include "coreCommon/platform/testIInput.h"

#include <cstddef>
#include <cstring>
#include <new>

TEST_CASE_TEMPLATE_INVOKE(iinput_contract, NC::InputGLFW);

namespace
{
    void sendKeyEvent(const NC::KeyCode key, const int action)
    {
        NC::InputGLFW::keyCallback(
            nullptr, static_cast<int>(key), 0, action, 0
        );
    }

    constexpr NC::KeyCode otherKey = static_cast<NC::KeyCode>(GLFW_KEY_A);
} // namespace

TEST_CASE("InputGLFW contract")
{
    const ScopedFakeLoggerService loggerService = {};

    SUBCASE("Post-condition: PRESS marks the key as pressed")
    {
        NC::InputGLFW input = {};
        sendKeyEvent(NC::KeyCode::ESCAPE, GLFW_PRESS);
        CHECK(input.isKeyPressed(NC::KeyCode::ESCAPE));
    }

    SUBCASE("Post-condition: REPEAT keeps the key pressed")
    {
        NC::InputGLFW input = {};
        sendKeyEvent(NC::KeyCode::ESCAPE, GLFW_PRESS);
        sendKeyEvent(NC::KeyCode::ESCAPE, GLFW_REPEAT);
        CHECK(input.isKeyPressed(NC::KeyCode::ESCAPE));
    }

    SUBCASE("Post-condition: RELEASE marks the key as not pressed")
    {
        NC::InputGLFW input = {};
        sendKeyEvent(NC::KeyCode::ESCAPE, GLFW_PRESS);
        sendKeyEvent(NC::KeyCode::ESCAPE, GLFW_RELEASE);
        CHECK_FALSE(input.isKeyPressed(NC::KeyCode::ESCAPE));
    }

    SUBCASE("Invariant: an event for one key does not affect another")
    {
        NC::InputGLFW input = {};
        sendKeyEvent(NC::KeyCode::ESCAPE, GLFW_PRESS);
        CHECK_FALSE(input.isKeyPressed(otherKey));

        sendKeyEvent(otherKey, GLFW_PRESS);
        sendKeyEvent(otherKey, GLFW_RELEASE);
        CHECK(input.isKeyPressed(NC::KeyCode::ESCAPE));
    }

    SUBCASE("Post-condition: callbacks after destruction are ignored")
    {
        alignas(NC::InputGLFW) std::byte storage[sizeof(NC::InputGLFW)];
        NC::InputGLFW *const input = new (storage) NC::InputGLFW();
        input->~InputGLFW();

        std::byte snapshot[sizeof(NC::InputGLFW)];
        std::memcpy(snapshot, storage, sizeof(storage));

        sendKeyEvent(NC::KeyCode::ESCAPE, GLFW_PRESS);

        CHECK(std::memcmp(snapshot, storage, sizeof(storage)) == 0);
    }
}
