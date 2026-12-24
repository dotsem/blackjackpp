#pragma once

#include "SDL_fur_coat/cursor.hpp"
#include <unordered_map>

namespace presentation {

    class CursorManager {
    public:
        void begin_frame() noexcept;

        void request(sdl::CursorType type) noexcept;
        void apply();

        [[nodiscard]] sdl::CursorType requested() const noexcept;

    private:
        sdl::CursorType requested_{ sdl::CursorType::Default };
        std::unordered_map<sdl::CursorType, sdl::Cursor> cursors_;

        [[nodiscard]] SDL_Cursor* resolve(sdl::CursorType type);
    };

} // namespace presentation
