

#include "button.hpp"
#include "SDL3/SDL_mouse.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "SDL_fur_coat/cursor.hpp"

namespace presentation {

    bool Button::handle_event(const SDL_Event& event) {
        if (event.type == SDL_EVENT_MOUSE_MOTION) {
            const SDL_FPoint mouse{ .x = event.motion.x, .y = event.motion.y };
            const bool hovered = SDL_PointInRectFloat(&mouse, &rect_);
            if (hovered != is_hovered_) {
                is_hovered_ = hovered;
                if (is_hovered_) {
                    SDL_SetCursor(pointer_cursor_.get());
                    if (on_hover_) {
                        on_hover_();
                    }
                } else {
                    SDL_SetCursor(SDL_GetDefaultCursor());
                }
            }
            return false;
        }

        if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT) {
            const SDL_FPoint mouse{ .x = event.button.x, .y = event.button.y };
            is_pressed_ = SDL_PointInRectFloat(&mouse, &rect_);
            return false;
        }

        if (event.type == SDL_EVENT_MOUSE_BUTTON_UP && event.button.button == SDL_BUTTON_LEFT && is_pressed_) {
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
        const color::Color color_ = is_hovered_ ? hover_color_ : bg_color_;

        SDL_SetRenderDrawColor(renderer_, color_.r, color_.g, color_.b, color_.a);
        // TODO: square corners, use SDL_RenderTexture9Grid when polishing visuals
        SDL_RenderFillRect(renderer_, &rect_);

        if (label_) {
            label_->render(rect_.x + (rect_.w / 2.0F), rect_.y + (rect_.h / 2.0F), layout::Anchor::Center);
        }
    }
}