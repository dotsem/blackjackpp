#include "domain/game_test.hpp"
#include "presentation/views/table_view/table_display.hpp"
#include <gtest/gtest.h>

namespace {
    using namespace domain;
    using presentation::apply;
    using presentation::TableDisplay;

    constexpr Card Eight{ Suit::Hearts, Rank::Eight };
    constexpr Card OtherEight{ Suit::Spades, Rank::Eight };
    constexpr Card King{ Suit::Clubs, Rank::King };

    TableDisplay apply_all(TableDisplay display, const std::vector<GameEvent>& events) {
        for (const auto& event : events) {
            display = apply(std::move(display), event);
        }
        return display;
    }

    void expect_same_cards(const Hand& shown, const Hand& actual) {
        ASSERT_EQ(shown.size(), actual.size());
        for (size_t i = 0; i < shown.size(); ++i) {
            EXPECT_EQ(shown.cards().at(i).card, actual.cards().at(i).card);
            EXPECT_EQ(shown.cards().at(i).is_face_up, actual.cards().at(i).is_face_up);
        }
    }

    // Folding a real game's events must land on what the game holds; this catches apply() drifting from the rules.
    void expect_matches_game(const TableDisplay& display, const Game& game) {
        EXPECT_EQ(display.state, game.state());
        EXPECT_EQ(display.chips, game.player().chips());
        EXPECT_EQ(display.active_hand, game.player().active_hand_index());
        expect_same_cards(display.dealer, game.dealer().hand());
        ASSERT_EQ(display.hands.size(), game.player().hands().size());
        for (size_t i = 0; i < display.hands.size(); ++i) {
            expect_same_cards(display.hands.at(i).hand, game.player().hands().at(i).hand);
            EXPECT_EQ(display.hands.at(i).bet, game.player().hands().at(i).bet);
            EXPECT_EQ(display.hands.at(i).outcome, game.player().hands().at(i).outcome);
        }
    }

    TEST(TableDisplayTest, FollowsGameThroughStand) {
        Game game = test_helpers::create_game();
        TableDisplay display{ .chips = game.player().chips() };

        game.start_round(100);
        display = apply_all(std::move(display), game.poll_events());
        expect_matches_game(display, game);
        EXPECT_EQ(display.total_bet, 100);

        game.stand();
        display = apply_all(std::move(display), game.poll_events());
        expect_matches_game(display, game);
        ASSERT_TRUE(display.round_summary.has_value());
        EXPECT_EQ(display.round_summary->total_bet, game.round_summary().total_bet);
        EXPECT_EQ(display.round_summary->total_payout, game.round_summary().total_payout);
    }

    TEST(TableDisplayTest, FollowsGameThroughDoubleDown) {
        Game game = test_helpers::create_game();
        TableDisplay display{ .chips = game.player().chips() };

        game.start_round(100);
        if (game.state() != GameState::PlayerTurn) {
            GTEST_SKIP() << "unshuffled deck dealt a blackjack";
        }
        game.double_down();
        display = apply_all(std::move(display), game.poll_events());
        expect_matches_game(display, game);
        EXPECT_EQ(display.total_bet, 200);
    }

    TEST(TableDisplayTest, NextRoundClearsTheTable) {
        Game game = test_helpers::create_game();
        TableDisplay display{ .chips = game.player().chips() };

        game.start_round(100);
        game.stand();
        display = apply_all(std::move(display), game.poll_events());
        ASSERT_TRUE(display.round_summary.has_value());
        ASSERT_FALSE(display.dealer.is_empty());

        game.next_round();
        display = apply_all(std::move(display), game.poll_events());

        expect_matches_game(display, game);
        EXPECT_TRUE(display.dealer.is_empty());
        EXPECT_EQ(display.total_bet, 0);
        EXPECT_FALSE(display.round_summary.has_value());
    }

    TEST(TableDisplayTest, HoleCardStaysHiddenUntilRevealed) {
        TableDisplay display;
        display = apply(std::move(display), CardDealtEvent{ .card = King, .is_dealer = true, .is_face_up = true });
        display = apply(std::move(display), CardDealtEvent{ .card = Eight, .is_dealer = true, .is_face_up = false });
        EXPECT_EQ(display.dealer.value(true), 10);

        display = apply(std::move(display), HoleCardRevealedEvent{ .card = Eight });
        EXPECT_EQ(display.dealer.value(true), 18);
    }

    TEST(TableDisplayTest, SplitMovesSecondCardToNewHand) {
        TableDisplay display{ .chips = 900, .total_bet = 100 };
        display.hands.at(0).bet = 100;
        display = apply(std::move(display), CardDealtEvent{ .card = Eight });
        display = apply(std::move(display), CardDealtEvent{ .card = OtherEight });

        display = apply(std::move(display), HandSplitEvent{ .source_hand_index = 0, .new_hand_index = 1, .split_bet = 100, .remaining_chips = 800 });

        ASSERT_EQ(display.hands.size(), 2);
        ASSERT_EQ(display.hands.at(0).hand.size(), 1);
        ASSERT_EQ(display.hands.at(1).hand.size(), 1);
        EXPECT_EQ(display.hands.at(0).hand.cards().at(0).card, Eight);
        EXPECT_EQ(display.hands.at(1).hand.cards().at(0).card, OtherEight);
        EXPECT_EQ(display.hands.at(1).bet, 100);
        EXPECT_TRUE(display.hands.at(1).is_from_split);
        EXPECT_EQ(display.chips, 800);
        EXPECT_EQ(display.total_bet, 200);
    }

    TEST(TableDisplayPromptTest, BettingShowsPendingBet) {
        const TableDisplay display{ .chips = 1000 };
        EXPECT_EQ(presentation::prompt(display, 75), "Play Blackjack! (B: Bet 75)");
    }

    TEST(TableDisplayPromptTest, BrokePlayerCannotBet) {
        const TableDisplay display{ .chips = presentation::MinBet - 1 };
        EXPECT_EQ(presentation::prompt(display, presentation::MinBet), "You lost all your money! Restart your computer to play again.");
    }

    TEST(TableDisplayPromptTest, TurnPrompts) {
        EXPECT_EQ(presentation::prompt(TableDisplay{ .state = GameState::PlayerTurn }, 50), "Hit (SPACE) Or Stand (ENTER)");
        EXPECT_EQ(presentation::prompt(TableDisplay{ .state = GameState::DealerTurn }, 50), "Dealer's Turn...");
        EXPECT_EQ(presentation::prompt(TableDisplay{ .state = GameState::Dealing }, 50), "");
    }
}
