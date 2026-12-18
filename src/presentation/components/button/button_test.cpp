#include "presentation/components/button/button.hpp"
#include <SDL3/SDL_events.h>
#include <gtest/gtest.h>

namespace {
    using presentation::Button;

    constexpr SDL_FRect Rect{ .x = 10.0F, .y = 10.0F, .w = 100.0F, .h = 50.0F };
    constexpr float Inside = 50.0F;
    constexpr float Outside = 500.0F;

    Button make_button() {
        return { nullptr, Rect, presentation::color::Color{ 0, 0, 0, 255 } };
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
}
