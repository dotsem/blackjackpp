#include "presentation/cursor_manager.hpp"
#include <gtest/gtest.h>

namespace {
    using presentation::CursorManager;
    using sdl::CursorType;

    TEST(CursorManagerTest, StartsAtDefault) {
        const CursorManager cursors;
        EXPECT_EQ(cursors.requested(), CursorType::Default);
    }

    TEST(CursorManagerTest, LastRequestWins) {
        CursorManager cursors;
        cursors.begin_frame();
        cursors.request(CursorType::Pointer);
        cursors.request(CursorType::No);
        EXPECT_EQ(cursors.requested(), CursorType::No);
    }

    TEST(CursorManagerTest, RequestDoesNotOutliveItsFrame) {
        CursorManager cursors;
        cursors.request(CursorType::Pointer);
        ASSERT_EQ(cursors.requested(), CursorType::Pointer);
        cursors.begin_frame();
        EXPECT_EQ(cursors.requested(), CursorType::Default);
    }
}
