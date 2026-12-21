#include "presentation/views/table_view/table_hud.hpp"
#include "presentation/color.hpp"
#include "presentation/layout.hpp"
#include <format>
#include <string>

namespace presentation {

    TableHud::TableHud(SDL_Renderer* renderer, FontManager& fonts)
        : balance_label_(renderer, fonts.md(), "", color::Color{ 255, 255, 255, 255 })
        , action_prompt_label_(renderer, fonts.xxl(), "", color::Color{ 255, 255, 255, 255 }) {
    }

    void TableHud::render() {
        balance_label_.render(layout::TableCenterX, layout::BorderPadding, layout::Anchor::TopCenter);
        action_prompt_label_.render(layout::TableCenterX, layout::TableCenterY, layout::Anchor::Center);
    }

    void TableHud::set_balance(int chips, int current_bet) {
        if (current_bet > 0) {
            balance_label_.set_text(std::format("Bet: {} | Balance: {}", current_bet, chips));
        } else {
            balance_label_.set_text(std::format("Balance: {}", chips));
        }
    }

    void TableHud::set_prompt(std::string prompt) {
        action_prompt_label_.set_text(std::move(prompt));
    }

    void TableHud::clear() {
        balance_label_.set_text("");
        action_prompt_label_.set_text("");
    }

} // namespace presentation
