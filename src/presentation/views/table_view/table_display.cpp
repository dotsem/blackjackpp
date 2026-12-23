#include "presentation/views/table_view/table_display.hpp"
#include <algorithm>
#include <format>
#include <variant>

namespace presentation {

    namespace {
        struct ApplyEvent {
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-const-or-ref-data-members): temporary visitor that is never assigned, the reference only guarantees non-null
            TableDisplay& display;

            void operator()(const domain::GameStateChangedEvent& e) const {
                display.state = e.new_state;
                if (e.new_state == domain::GameState::WaitingForBets) {
                    display.dealer = domain::Hand{};
                    display.hands = { domain::PlayerHand{} };
                    display.active_hand = 0;
                    display.total_bet = 0;
                    display.round_summary.reset();
                }
            }

            void operator()(const domain::BetPlacedEvent& e) const {
                display.hands.at(0).bet = e.bet_amount;
                display.total_bet = e.total_bet;
                display.chips = e.remaining_chips;
            }

            void operator()(const domain::RoundStartedEvent& /*e*/) const {
                // the bet is placed before this event, so keep it and only clear the cards
                display.dealer = domain::Hand{};
                const int bet = display.hands.at(0).bet;
                display.hands = { domain::PlayerHand{ .bet = bet } };
                display.active_hand = 0;
                display.round_summary.reset();
            }

            void operator()(const domain::CardDealtEvent& e) const {
                if (e.is_dealer) {
                    display.dealer.add_card(e.card, e.is_face_up);
                } else {
                    display.hands.at(e.hand_index).hand.add_card(e.card, e.is_face_up);
                }
            }

            void operator()(const domain::ActiveHandChangedEvent& e) const {
                display.active_hand = e.current_hand_index;
            }

            void operator()(const domain::HandSplitEvent& e) const {
                // shortcut: mirrors Player::split moving the last card, upgrade to carrying the resulting hands in HandSplitEvent once split is wired up
                domain::PlayerHand new_hand{ .bet = e.split_bet, .is_from_split = true };
                new_hand.hand.add_card(display.hands.at(e.source_hand_index).hand.pop());
                display.hands.resize(std::max(display.hands.size(), e.new_hand_index + 1));
                display.hands.at(e.new_hand_index) = std::move(new_hand);
                display.total_bet += e.split_bet;
                display.chips = e.remaining_chips;
            }

            void operator()(const domain::HandDoubledDownEvent& e) const {
                display.hands.at(e.hand_index).bet = e.total_hand_bet;
                display.total_bet += e.added_bet;
                display.chips = e.remaining_chips;
            }

            void operator()(const domain::HandStoodEvent& e) const {
                display.hands.at(e.hand_index).stand = true;
            }

            void operator()(const domain::HandBustedEvent& e) const {
                display.hands.at(e.hand_index).outcome = domain::HandOutcome::Busted;
            }

            void operator()(const domain::HoleCardRevealedEvent& /*e*/) const {
                display.dealer.reveal_all();
            }

            void operator()(const domain::RoundOverEvent& e) const {
                display.chips = e.final_chips;
                display.round_summary = domain::RoundSummary{ .total_bet = display.total_bet, .total_payout = e.total_payout };
                for (std::size_t i = 0; i < e.hand_outcomes.size() && i < display.hands.size(); ++i) {
                    display.hands.at(i).outcome = e.hand_outcomes.at(i);
                }
            }

            // TODO: show a shoe reshuffle notification
            void operator()(const domain::DeckReshuffledEvent& /*e*/) const {
            }

            void operator()(const domain::DealerTurnStartedEvent& /*e*/) const {
            }
        };
    }

    TableDisplay apply(TableDisplay display, const domain::GameEvent& event) {
        std::visit(ApplyEvent{ display }, event);
        return display;
    }

    std::string prompt(const TableDisplay& display, int pending_bet) {
        switch (display.state) {
            case domain::GameState::WaitingForBets:
                if (display.chips < MinBet) {
                    return "You lost all your money! Restart your computer to play again.";
                }
                return std::format("Play Blackjack! (B: Bet {})", pending_bet);
            case domain::GameState::PlayerTurn:
                return "Hit (SPACE) Or Stand (ENTER)";
            case domain::GameState::DealerTurn:
                return "Dealer's Turn...";
            case domain::GameState::Dealing:
            case domain::GameState::RoundOver:
                return {};
        }
        return {};
    }

} // namespace presentation
