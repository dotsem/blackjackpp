#pragma once

#include "SDL_fur_coat/cursor.hpp"
#include "presentation/color.hpp"
#include "presentation/components/text/text.hpp"
#include <functional>
#include <optional>
#include <string>

namespace presentation {
    class Button {

    public:
        using Callback = std::function<void()>;

        Button(SDL_Renderer* renderer, SDL_FRect rect, color::Color bg_color)
            : renderer_(renderer)
            , rect_(rect)
            , bg_color_(bg_color)
            , hover_color_(bg_color_.darken(0.2F)) {
        }

        ~Button() = default;

        Button(const Button&) = delete;
        Button& operator=(const Button&) = delete;
        Button(Button&&) noexcept = default;
        Button& operator=(Button&&) noexcept = default;

        template<typename Self>
        Self&& with_text(this Self&& self, const sdl::Font& font, color::Color color, std::string text) {
            self.label_.emplace(self.renderer_, font, std::move(text), color);
            return std::forward<Self>(self);
        }

        [[nodiscard]] std::optional<std::string> text() const {
            if (label_) {
                return label_->text();
            }
            return std::nullopt;
        }

        template<typename Self>
        Self&& set_text(this Self&& self, std::string text) {
            if (self.label_) {
                self.label_->set_text(std::move(text));
            }
            return std::forward<Self>(self);
        }

        [[nodiscard]] SDL_FRect rect() const {
            return rect_;
        }

        template<typename Self>
        Self&& set_rect(this Self&& self, SDL_FRect rect) {
            self.rect_ = rect;
            return std::forward<Self>(self);
        }

        [[nodiscard]] color::Color background_color() const {
            return bg_color_;
        }

        template<typename Self>
        Self&& set_background_color(this Self&& self, color::Color color) {
            self.bg_color_ = color;
            return std::forward<Self>(self);
        }

        [[nodiscard]] std::optional<color::Color> text_color() const {
            if (label_) {
                return label_->color();
            }
            return std::nullopt;
        }

        template<typename Self>
        Self&& set_text_color(this Self&& self, color::Color color) {
            if (self.label_) {
                self.label_->set_color(color);
            }
            return std::forward<Self>(self);
        }

        [[nodiscard]] color::Color hover_color() const {
            return hover_color_;
        }

        template<typename Self>
        Self&& set_hover_color(this Self&& self, color::Color color) {
            self.hover_color_ = color;
            return std::forward<Self>(self);
        }

        template<typename Self>
        Self&& on_press(this Self&& self, Callback cb) {
            self.on_press_ = std::move(cb);
            return std::forward<Self>(self);
        }

        template<typename Self>
        Self&& on_hover(this Self&& self, Callback cb) {
            self.on_hover_ = std::move(cb);
            return std::forward<Self>(self);
        }

        template<typename Self>
        Self&& disable(this Self&& self) {
            self.is_disabled_ = true;
            self.is_pressed_ = false;
            if (self.is_hovered_) {
                SDL_SetCursor(self.disabled_cursor_.get());
            }
            return std::forward<Self>(self);
        }

        template<typename Self>
        Self&& enable(this Self&& self) {
            self.is_disabled_ = false;
            return std::forward<Self>(self);
        }

        bool handle_event(const SDL_Event& event);
        void render() const;

    private:
        SDL_Renderer* renderer_;
        SDL_FRect rect_;
        color::Color bg_color_;
        color::Color hover_color_;
        std::optional<Text> label_;
        bool is_hovered_ = false;
        bool is_pressed_ = false;
        bool is_disabled_ = false;

        Callback on_hover_;
        Callback on_press_;

        sdl::Cursor pointer_cursor_{ sdl::CursorType::Pointer };
        sdl::Cursor disabled_cursor_{ sdl::CursorType::No };

        [[nodiscard]] color::Color current_color() const;
    };
}