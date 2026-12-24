#include "presentation/components/button/button.hpp"
#include "presentation/cursor_manager.hpp"
#include <SDL3/SDL_events.h>
#include <gtest/gtest.h>

namespace {
    using presentation::Button;
    using presentation::CursorManager;
    using sdl::CursorType;

    constexpr SDL_FRect Rect{ .x = 10.0F, .y = 10.0F, .w = 100.0F, .h = 50.0F };
    constexpr float Inside = 50.0F;
    constexpr float Outside = 500.0F;

    Button make_button(CursorManager& cursors) {
        return { nullptr, cursors, Rect, presentation::color::Color{ 0, 0, 0, 255 } };
    }

    // for tests that don't look at the cursor
    Button make_button() {
        static CursorManager ignored;
        return make_button(ignored);
    }

    CursorType cursor_after_frame(CursorManager& cursors, const Button& button) {
        cursors.begin_frame();
        button.render();
        return cursors.requested();
    }

    SDL_Event mouse_button(SDL_EventType type, float x, float y) {
        SDL_Event e{};
        e.type = type;
        e.button.button = SDL_BUTTON_LEFT;
        e.button.x = x;
        e.button.y = y;
        return e;
    }

    SDL_Event mouse_motion(float x, float y) {
        SDL_Event e{};
        e.type = SDL_EVENT_MOUSE_MOTION;
        e.motion.x = x;
        e.motion.y = y;
        return e;
    }

    TEST(ButtonTest, ClickInsideReportsClickOnRelease) {
        auto button = make_button();
        EXPECT_FALSE(button.handle_event(mouse_button(SDL_EVENT_MOUSE_BUTTON_DOWN, Inside, Inside)));
        EXPECT_TRUE(button.handle_event(mouse_button(SDL_EVENT_MOUSE_BUTTON_UP, Inside, Inside)));
    }

    TEST(ButtonTest, HoverIsNotAClick) {
        auto button = make_button();
        EXPECT_FALSE(button.handle_event(mouse_motion(Inside, Inside)));
    }

    TEST(ButtonTest, ReleaseOutsideIsNotAClick) {
        auto button = make_button();
        button.handle_event(mouse_button(SDL_EVENT_MOUSE_BUTTON_DOWN, Inside, Inside));
        EXPECT_FALSE(button.handle_event(mouse_button(SDL_EVENT_MOUSE_BUTTON_UP, Outside, Outside)));
    }

    TEST(ButtonTest, ReleaseWithoutPressIsNotAClick) {
        auto button = make_button();
        EXPECT_FALSE(button.handle_event(mouse_button(SDL_EVENT_MOUSE_BUTTON_UP, Inside, Inside)));
    }

    TEST(ButtonTest, ClickFiresOnPress) {
        bool pressed = false;
        auto button = make_button();
        button.on_press([&pressed] {
            pressed = true;
        });
        button.handle_event(mouse_button(SDL_EVENT_MOUSE_BUTTON_DOWN, Inside, Inside));
        button.handle_event(mouse_button(SDL_EVENT_MOUSE_BUTTON_UP, Inside, Inside));
        EXPECT_TRUE(pressed);
    }

    TEST(ButtonTest, DisabledButtonIgnoresClick) {
        bool pressed = false;
        auto button = make_button();
        button.on_press([&pressed] {
            pressed = true;
        });
        button.disable();
        button.handle_event(mouse_button(SDL_EVENT_MOUSE_BUTTON_DOWN, Inside, Inside));
        EXPECT_FALSE(button.handle_event(mouse_button(SDL_EVENT_MOUSE_BUTTON_UP, Inside, Inside)));
        EXPECT_FALSE(pressed);
    }

    TEST(ButtonTest, DisabledWhilePressedIgnoresRelease) {
        auto button = make_button();
        button.handle_event(mouse_button(SDL_EVENT_MOUSE_BUTTON_DOWN, Inside, Inside));
        button.disable();
        button.enable();
        EXPECT_FALSE(button.handle_event(mouse_button(SDL_EVENT_MOUSE_BUTTON_UP, Inside, Inside)));
    }

    TEST(ButtonTest, ReEnabledButtonClicks) {
        auto button = make_button();
        button.disable();
        button.enable();
        button.handle_event(mouse_button(SDL_EVENT_MOUSE_BUTTON_DOWN, Inside, Inside));
        EXPECT_TRUE(button.handle_event(mouse_button(SDL_EVENT_MOUSE_BUTTON_UP, Inside, Inside)));
    }

    TEST(ButtonCursorTest, NotHoveredKeepsDefault) {
        CursorManager cursors;
        auto button = make_button(cursors);
        EXPECT_EQ(cursor_after_frame(cursors, button), CursorType::Default);
    }

    TEST(ButtonCursorTest, HoverRequestsPointerEveryFrame) {
        CursorManager cursors;
        auto button = make_button(cursors);
        button.handle_event(mouse_motion(Inside, Inside));
        EXPECT_EQ(cursor_after_frame(cursors, button), CursorType::Pointer);
        EXPECT_EQ(cursor_after_frame(cursors, button), CursorType::Pointer);
    }

    TEST(ButtonCursorTest, LeavingRestoresDefault) {
        CursorManager cursors;
        auto button = make_button(cursors);
        button.handle_event(mouse_motion(Inside, Inside));
        button.handle_event(mouse_motion(Outside, Outside));
        EXPECT_EQ(cursor_after_frame(cursors, button), CursorType::Default);
    }

    TEST(ButtonCursorTest, FollowsDisableAndEnableWhileHovered) {
        CursorManager cursors;
        auto button = make_button(cursors);
        button.handle_event(mouse_motion(Inside, Inside));
        button.disable();
        EXPECT_EQ(cursor_after_frame(cursors, button), CursorType::No);
        button.enable();
        EXPECT_EQ(cursor_after_frame(cursors, button), CursorType::Pointer);
    }
}
