#pragma once

#include "domain/event.hpp"
#include "domain/game.hpp"
#include "domain/hand.hpp"
#include "domain/player.hpp"
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace presentation {

    inline constexpr int MinBet = 50;
    inline constexpr int MaxBet = 10000;
    inline constexpr int BetStep = 25;

    struct TableDisplay {
        domain::GameState state{ domain::GameState::WaitingForBets };
        domain::Hand dealer{};
        std::vector<domain::PlayerHand> hands{ domain::PlayerHand{} };
        std::size_t active_hand{ 0 };
        int chips{ 0 };
        int total_bet{ 0 };
        std::optional<domain::RoundSummary> round_summary{ std::nullopt };
    };

    [[nodiscard]] TableDisplay apply(TableDisplay display, const domain::GameEvent& event);

    [[nodiscard]] std::string prompt(const TableDisplay& display, int pending_bet);

} // namespace presentation
