#pragma once

#include "presentation/assets/font_manager.hpp"
#include "presentation/components/button/button.hpp"
#include "presentation/cursor_manager.hpp"
#include <SDL3/SDL_render.h>
#include <cstdint>
#include <optional>

namespace presentation {

    enum class BetAction : std::uint8_t {
        Decrease,
        Increase,
        Play,
    };

    class BetControls {
    public:
        BetControls(SDL_Renderer* renderer, FontManager& fonts, CursorManager& cursors);

        /// Returns the action of the button the event clicked, if any.
        std::optional<BetAction> handle_event(const SDL_Event& event);
        void render() const;
        void set_enabled(BetAction action, bool enabled);
        [[nodiscard]] bool is_enabled(BetAction action) const;

    private:
        Button decrease_bet_button_;
        Button increase_bet_button_;
        Button play_button_;
    };

} // namespace presentation
