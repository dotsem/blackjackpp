

#include "button.hpp"
#include "SDL3/SDL_mouse.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "SDL_fur_coat/cursor.hpp"

namespace presentation {

    bool Button::handle_event(const SDL_Event& event) {
        // TODO: near cognitive threshold, refactor once exceeded
        if (event.type == SDL_EVENT_MOUSE_MOTION) {
            const SDL_FPoint mouse{ .x = event.motion.x, .y = event.motion.y };
            const bool hovered = SDL_PointInRectFloat(&mouse, &rect_);
            if (hovered != is_hovered_) {
                is_hovered_ = hovered;
                if (is_hovered_) {
                    if (is_disabled_) {
                        SDL_SetCursor(disabled_cursor_.get());
                    } else {
                        SDL_SetCursor(pointer_cursor_.get());
                        if (on_hover_) {
                            on_hover_();
                        }
                    }
                } else {
                    SDL_SetCursor(SDL_GetDefaultCursor());
                }
            }
            return false;
        }

        if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT && !is_disabled_) {
            const SDL_FPoint mouse{ .x = event.button.x, .y = event.button.y };
            is_pressed_ = SDL_PointInRectFloat(&mouse, &rect_);
            return false;
        }

        if (event.type == SDL_EVENT_MOUSE_BUTTON_UP && event.button.button == SDL_BUTTON_LEFT && is_pressed_ && !is_disabled_) {
            is_pressed_ = false;
            const SDL_FPoint mouse{ .x = event.button.x, .y = event.button.y };
            if (!SDL_PointInRectFloat(&mouse, &rect_)) {
                return false;
            }
            if (on_press_) {
                on_press_();
            }
            return true;
        }

        return false;
    }

    void Button::render() const {
        const color::Color color_ = current_color();

        SDL_SetRenderDrawColor(renderer_, color_.r, color_.g, color_.b, color_.a);
        // TODO: square corners, use SDL_RenderTexture9Grid when polishing visuals
        SDL_RenderFillRect(renderer_, &rect_);

        if (label_) {
            label_->render(rect_.x + (rect_.w / 2.0F), rect_.y + (rect_.h / 2.0F), layout::Anchor::Center);
        }
    }

    color::Color Button::current_color() const {
        if (is_disabled_) {
            return color::Gray;
        }
        if (is_hovered_) {
            return hover_color_;
        }
        return bg_color_;
    }

}