#include "presentation/views/table_view/bet_controls.hpp"
#include "presentation/color.hpp"
#include "presentation/layout.hpp"

namespace presentation {

    namespace {
        constexpr float YOffset = layout::TableCenterY + 50.0F;
    }

    BetControls::BetControls(SDL_Renderer* renderer, FontManager& fonts, CursorManager& cursors)
        : decrease_bet_button_(renderer, cursors, SDL_FRect{ .x = layout::TableCenterX - 380.0F, .y = YOffset, .w = 200.0F, .h = 50.0F }, color::Red)
        , increase_bet_button_(renderer, cursors, SDL_FRect{ .x = layout::TableCenterX + 180.0F, .y = YOffset, .w = 200.0F, .h = 50.0F }, color::Red)
        , play_button_(renderer, cursors, SDL_FRect{ .x = layout::centerXInWindow(300.0F), .y = YOffset, .w = 300.0F, .h = 75.0F }, color::Red) {
        decrease_bet_button_.with_text(fonts.sm(), color::White, "Decrease Bet");
        increase_bet_button_.with_text(fonts.sm(), color::White, "Increase Bet");
        play_button_.with_text(fonts.lg(), color::White, "Play");
    }

    std::optional<BetAction> BetControls::handle_event(const SDL_Event& event) {
        if (decrease_bet_button_.handle_event(event)) {
            return BetAction::Decrease;
        }
        if (increase_bet_button_.handle_event(event)) {
            return BetAction::Increase;
        }
        if (play_button_.handle_event(event)) {
            return BetAction::Play;
        }
        return std::nullopt;
    }

    void BetControls::set_enabled(BetAction action, bool enabled) {
        Button* button = nullptr;
        switch (action) {
            case BetAction::Decrease:
                button = &decrease_bet_button_;
                break;
            case BetAction::Increase:
                button = &increase_bet_button_;
                break;
            case BetAction::Play:
                button = &play_button_;
                break;
        }
        if (enabled) {
            button->enable();
        } else {
            button->disable();
        }
    }

    void BetControls::render() const {
        decrease_bet_button_.render();
        increase_bet_button_.render();
        play_button_.render();
    }

} // namespace presentation
