#pragma once

#include <cstdint>

namespace {
    const int AceValue = 11;
    const int FaceCardValue = 10;
}

namespace domain {
    constexpr int blackjack_num = 21;

    //! keep this order, as the spritesheet depends on it
    enum class Suit : std::uint8_t {
        Hearts = 0,
        Diamonds,
        Clubs,
        Spades,
        Count, // not a real suit, used for iteration
    };
    enum class Rank : std::uint8_t {
        Ace = 1,
        Two = 2,
        Three = 3,
        Four = 4,
        Five = 5,
        Six = 6,
        Seven = 7,
        Eight = 8,
        Nine = 9,
        Ten = 10,
        Jack = 11,
        Queen = 12,
        King = 13,
        Count = 14, // not a real rank, used for iteration
    };

    class Card {
    public:
        constexpr Card(Suit suit, Rank rank) noexcept
            : suit_(suit)
            , rank_(rank) {
        }

        bool operator==(const Card&) const = default;

        [[nodiscard]] constexpr Suit suit() const noexcept {
            return suit_;
        }

        [[nodiscard]] constexpr Rank rank() const noexcept {
            return rank_;
        }

        [[nodiscard]] constexpr int blackjack_value() const noexcept {
            if (rank_ >= Rank::Jack && rank_ <= Rank::King) {
                return FaceCardValue;
            }
            if (rank_ == Rank::Ace) {
                return AceValue; // hand evaluator will handle the case where Ace can be 1 or 11
            }
            return static_cast<int>(rank_);
        }

    private:
        Suit suit_;
        Rank rank_;
    };
} // namespace domain