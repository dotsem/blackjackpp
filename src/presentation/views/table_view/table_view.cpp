#include "presentation/views/table_view/table_view.hpp"
#include "SDL3/SDL_keycode.h"
#include "domain/event.hpp"
#include "domain/game.hpp"
#include "domain/game_state.hpp"
#include "presentation/layout.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>

namespace presentation {

    TableView::TableView(SDL_Renderer* renderer, TextureManager& textures, FontManager& fonts, CursorManager& cursors, domain::Game* game)
        : renderer_(renderer)
        // , textures_(&textures)
        // , fonts_(&fonts)
        , game_(game)
        , card_sprites_(CardSpriteSheet::load(textures))
        , background_(renderer_, card_sprites_)
        , dealer_hand_view_(renderer_, fonts, card_sprites_, ScorePlacement::Below)
        , player_hand_view_(renderer_, fonts, card_sprites_)
        , table_hud_(renderer_, fonts)
        , bet_controls_(renderer_, fonts, cursors)
        , round_overlay_(renderer_, fonts) {
        card_sprites_.set_scale(CARD_SCALE);
        display_.state = game_->state();
        display_.chips = game_->player().chips();
        poll_game_events();
    }

    SDL_AppResult TableView::handle_event(const SDL_Event& event) {
        if (event.type == SDL_EVENT_QUIT) {
            return SDL_APP_SUCCESS;
        }
        if (event.type == SDL_EVENT_KEY_DOWN) {
            return handle_key_down(event.key.key);
        }
        // motion always goes through: hidden buttons would otherwise return with a stale hover state
        if (event.type == SDL_EVENT_MOUSE_MOTION || game_->state() == domain::GameState::WaitingForBets) {
            if (const auto action = bet_controls_.handle_event(event)) {
                apply_bet_action(*action);
            }
        }
        return SDL_APP_CONTINUE;
    }

    SDL_AppResult TableView::handle_key_down(SDL_Keycode key) {
        switch (key) {
            case SDLK_ESCAPE:
                return SDL_APP_SUCCESS;
            case SDLK_SPACE:
                if (game_->can_hit()) {
                    game_->hit();
                }
                break;
            case SDLK_RETURN:
                if (game_->can_stand()) {
                    game_->stand();
                } else if (game_->state() == domain::GameState::RoundOver) {
                    game_->next_round();
                }
                break;
            case SDLK_D:
                if (game_->can_double_down()) {
                    game_->double_down();
                }
                break;
            case SDLK_S:
                if (game_->can_split()) {
                    // game_->split();
                }
                break;
            case SDLK_B:
                apply_bet_action(BetAction::Play);
                break;
            case SDLK_UP:
                apply_bet_action(BetAction::Increase);
                break;
            case SDLK_DOWN:
                apply_bet_action(BetAction::Decrease);
                break;
            default:
                break;
        }
        return SDL_APP_CONTINUE;
    }

    void TableView::apply_bet_action(BetAction action) {
        switch (action) {
            case BetAction::Decrease:
                adjust_bet(-BetStep);
                break;
            case BetAction::Increase:
                adjust_bet(BetStep);
                break;
            case BetAction::Play:
                if (game_->can_place_bet(temp_bet_amount_)) {
                    game_->start_round(temp_bet_amount_);
                    temp_bet_amount_ = MinBet;
                }
                break;
        }
    }

    void TableView::adjust_bet(int delta) {
        if (can_adjust_bet(delta)) {
            temp_bet_amount_ += delta;
        }
    }

    bool TableView::can_adjust_bet(int delta) const {
        const int new_bet = temp_bet_amount_ + delta;
        return new_bet >= MinBet && new_bet <= MaxBet && game_->can_place_bet(new_bet);
    }

    void TableView::refresh_bet_controls() {
        bet_controls_.set_enabled(BetAction::Decrease, can_adjust_bet(-BetStep));
        bet_controls_.set_enabled(BetAction::Increase, can_adjust_bet(BetStep));
        bet_controls_.set_enabled(BetAction::Play, game_->can_place_bet(temp_bet_amount_));
    }

    void TableView::poll_game_events() {
        for (const auto& event : game_->poll_events()) {
            display_ = apply(std::move(display_), event);
        }
    }

    SDL_AppResult TableView::tick(float dt) {
        std::ignore = dt;

        poll_game_events();

        // shortcut: deck size is read from Game, so it runs ahead of the shown cards once deals animate
        background_.render(game_->deck().cards().size());

        dealer_hand_view_.render(display_.dealer, layout::BorderPadding, layout::BorderPadding);

        const float player_y = layout::VirtualHeight - layout::BorderPadding - card_sprites_.card_height();
        player_hand_view_.render(display_.hands, layout::BorderPadding, player_y, display_.active_hand);

        if (display_.state == domain::GameState::RoundOver && display_.round_summary) {
            round_overlay_.show(*display_.round_summary, display_.chips, display_.hands.at(display_.active_hand).outcome_to_string());
            round_overlay_.render();
        } else {
            table_hud_.set_balance(display_.chips, display_.total_bet);
            table_hud_.set_prompt(prompt(display_, temp_bet_amount_));
            table_hud_.render();
            if (display_.state == domain::GameState::WaitingForBets) {
                refresh_bet_controls();
                bet_controls_.render();
            }
        }

        SDL_RenderPresent(renderer_);
        return SDL_APP_CONTINUE;
    }

} // namespace presentation
