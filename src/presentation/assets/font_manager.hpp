#pragma once

#include "SDL_fur_coat/font.hpp"
#include <array>
#include <cstdint>
#include <string>

namespace presentation {
    enum class FontSize : std::uint8_t {
        xs,
        sm,
        md,
        lg,
        xl,
        xxl,
        count,
    };

    class FontManager {
    public:
        explicit FontManager(const std::string& font_path)
            : fonts_{
                sdl::Font(font_path, 28.0F),
                sdl::Font(font_path, 36.0F),
                sdl::Font(font_path, 48.0F),
                sdl::Font(font_path, 56.0F),
                sdl::Font(font_path, 96.0F),
                sdl::Font(font_path, 128.0F),
            } {
        }

        template<FontSize Size>
        [[nodiscard]] const sdl::Font& get() const noexcept {
            return std::get<static_cast<std::size_t>(Size)>(fonts_);
        }

        template<FontSize Size>
        [[nodiscard]] sdl::Font& get() noexcept {
            return std::get<static_cast<std::size_t>(Size)>(fonts_);
        }

        [[nodiscard]] const sdl::Font& xs() const noexcept {
            return get<FontSize::xs>();
        }

        [[nodiscard]] const sdl::Font& sm() const noexcept {
            return get<FontSize::sm>();
        }

        [[nodiscard]] const sdl::Font& md() const noexcept {
            return get<FontSize::md>();
        }

        [[nodiscard]] const sdl::Font& lg() const noexcept {
            return get<FontSize::lg>();
        }

        [[nodiscard]] const sdl::Font& xl() const noexcept {
            return get<FontSize::xl>();
        }

        [[nodiscard]] const sdl::Font& xxl() const noexcept {
            return get<FontSize::xxl>();
        }

    private:
        std::array<sdl::Font, static_cast<std::uint8_t>(FontSize::count)> fonts_;
    };
}