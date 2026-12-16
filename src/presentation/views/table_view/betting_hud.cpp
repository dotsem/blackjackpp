#include "presentation/views/table_view/betting_hud.hpp"
#include "presentation/color.hpp"
#include "presentation/components/button/button.hpp"
#include "presentation/layout.hpp"
#include <format>
#include <iostream>

namespace presentation {

    namespace {
        constexpr float ButtonWidth = 80.0F;
        constexpr float ButtonHeight = 40.0F;
        constexpr float YOffset = layout::TableCenterY + 50.0F;
    }

    BettingHud::BettingHud(SDL_Renderer* renderer, FontManager& fonts)
        : renderer_(renderer)
        , fonts_(fonts)
        , balance_label_(renderer, fonts.lg(), "", color::Color{ 255, 255, 255, 255 })
        , action_prompt_label_(renderer, fonts.xxxl(), "", color::Color{ 255, 255, 255, 255 })
        , decrease_bet_button_(renderer, SDL_FRect{ .x = layout::TableCenterX - 380.0F, .y = YOffset, .w = 200.0F, .h = 50.0F }, color::Red)
        , increase_bet_button_(renderer, SDL_FRect{ .x = layout::TableCenterX + 180.0F, .y = YOffset, .w = 200.0F, .h = 50.0F }, color::Red)
        , play_button_(renderer, SDL_FRect{ .x = layout::centerXInWindow(300.0F), .y = YOffset, .w = 300.0F, .h = 75.0F }, color::Red) {
        decrease_bet_button_.with_text(fonts_.lg(), color::White, "Decrease Bet").on_press([] {
            std::cout << "decrease bet pressed!" << '\n';
        });

        increase_bet_button_.with_text(fonts_.lg(), color::White, "Increase Bet").on_press([] {
            std::cout << "increase bet pressed!" << '\n';
        });

        play_button_.with_text(fonts_.xl(), color::White, "Play").on_press([] {
            std::cout << "play pressed!" << '\n';
        });
    }

    void BettingHud::handle_event(const SDL_Event& event) {
        decrease_bet_button_.handle_event(event);
        increase_bet_button_.handle_event(event);
        play_button_.handle_event(event);
    }

    void BettingHud::render() {
        balance_label_.render(layout::TableCenterX, layout::BorderPadding, layout::Anchor::TopCenter);
        action_prompt_label_.render(layout::TableCenterX, layout::TableCenterY, layout::Anchor::Center);

        decrease_bet_button_.render();
        increase_bet_button_.render();
        play_button_.render();
    }

    void BettingHud::set_balance(int chips, int current_bet) {
        if (current_bet > 0) {
            balance_label_.set_text(std::format("Bet: {} | Balance: {}", current_bet, chips));
        } else {
            balance_label_.set_text(std::format("Balance: {}", chips));
        }
    }

    void BettingHud::set_prompt(std::string prompt) {
        action_prompt_label_.set_text(std::move(prompt));
    }

    void BettingHud::clear() {
        balance_label_.set_text("");
        action_prompt_label_.set_text("");
    }

} // namespace presentation
