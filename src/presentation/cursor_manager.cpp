#include "presentation/cursor_manager.hpp"

namespace presentation {

    void CursorManager::begin_frame() noexcept {
        requested_ = sdl::CursorType::Default;
    }

    void CursorManager::request(sdl::CursorType type) noexcept {
        requested_ = type;
    }

    void CursorManager::apply() {
        SDL_SetCursor(resolve(requested_));
    }

    sdl::CursorType CursorManager::requested() const noexcept {
        return requested_;
    }

    SDL_Cursor* CursorManager::resolve(sdl::CursorType type) {
        if (type != sdl::CursorType::Default) {
            if (SDL_Cursor* cursor = cursors_.try_emplace(type, type).first->second.get()) {
                return cursor;
            }
        }
        return SDL_GetDefaultCursor();
    }

} // namespace presentation
