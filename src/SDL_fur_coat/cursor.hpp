#pragma once

#include "SDL3/SDL_mouse.h"
#include "SDL_fur_coat/resource.hpp"

namespace sdl {
    using CursorHandle = UniqueResource<SDL_Cursor, SDL_DestroyCursor>;
    enum class CursorType : uint8_t {
        Default = SDL_SYSTEM_CURSOR_DEFAULT,
        IBeam = SDL_SYSTEM_CURSOR_TEXT,
        Wait = SDL_SYSTEM_CURSOR_WAIT,
        Crosshair = SDL_SYSTEM_CURSOR_CROSSHAIR,
        WaitArrow = SDL_SYSTEM_CURSOR_PROGRESS,
        SizeNWSE = SDL_SYSTEM_CURSOR_NWSE_RESIZE,
        SizeNESW = SDL_SYSTEM_CURSOR_NESW_RESIZE,
        SizeWE = SDL_SYSTEM_CURSOR_EW_RESIZE,
        SizeNS = SDL_SYSTEM_CURSOR_NS_RESIZE,
        SizeAll = SDL_SYSTEM_CURSOR_MOVE,
        No = SDL_SYSTEM_CURSOR_NOT_ALLOWED,
        Pointer = SDL_SYSTEM_CURSOR_POINTER,
        SizeNW = SDL_SYSTEM_CURSOR_NW_RESIZE,
        SizeN = SDL_SYSTEM_CURSOR_N_RESIZE,
        SizeNE = SDL_SYSTEM_CURSOR_NE_RESIZE,
        SizeE = SDL_SYSTEM_CURSOR_E_RESIZE,
        SizeSE = SDL_SYSTEM_CURSOR_SE_RESIZE,
        SizeS = SDL_SYSTEM_CURSOR_S_RESIZE,
        SizeSW = SDL_SYSTEM_CURSOR_SW_RESIZE,
        SizeW = SDL_SYSTEM_CURSOR_W_RESIZE,
    };

    class Cursor {
    public:
        Cursor(CursorType type)
            : cursor_(SDL_CreateSystemCursor(static_cast<SDL_SystemCursor>(type))) {
        }

        [[nodiscard]] SDL_Cursor* get() const noexcept {
            return cursor_.get();
        }

    private:
        CursorHandle cursor_;
    };
}