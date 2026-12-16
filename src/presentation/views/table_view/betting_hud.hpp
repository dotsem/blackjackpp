#pragma once

#include "presentation/assets/font_manager.hpp"
#include "presentation/components/button/button.hpp"
#include "presentation/components/text/text.hpp"
#include <SDL3/SDL_render.h>
#include <cstdint>
#include <optional>
#include <string>

namespace presentation {

    enum class BetAction : std::uint8_t {
        Decrease,
        Increase,
        Play
    };

    class BettingHud {
    public:
        BettingHud(SDL_Renderer* renderer, FontManager& fonts);

        /// Returns the action of the button the event clicked, if any.
        std::optional<BetAction> handle_event(const SDL_Event& event);
        void render();
        void set_balance(int chips, int current_bet = 0);
        void set_prompt(std::string prompt);
        void clear();

    private:
        SDL_Renderer* renderer_;
        FontManager& fonts_;
        Text balance_label_;
        Text action_prompt_label_;
        Button increase_bet_button_;
        Button decrease_bet_button_;
        Button play_button_;
    };

} // namespace presentation
