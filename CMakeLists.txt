cmake_minimum_required(VERSION 3.28)
project(blackjack++)

set(CMAKE_CXX_STANDARD 23)  
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

include(FetchContent)
# FIND_PACKAGE_ARGS: the nix shell provides prebuilt packages, so GIT_TAG only applies when none is installed
FetchContent_Declare(SDL3
  GIT_REPOSITORY https://github.com/libsdl-org/SDL
  GIT_TAG release-3.4.22
  FIND_PACKAGE_ARGS
)

FetchContent_Declare(SDL3_ttf
  GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
  GIT_TAG release-3.2.2
  FIND_PACKAGE_ARGS
)
set(SDLTTF_VENDORED ON CACHE BOOL "" FORCE)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.18.0
  # gtest headers get -isystem, so gcc's -Wsign-compare inside EXPECT_EQ doesn't trip our -Werror
  SYSTEM
  FIND_PACKAGE_ARGS NAMES GTest
)
FetchContent_MakeAvailable(SDL3 SDL3_ttf googletest)

add_library(warnings INTERFACE)
target_compile_options(warnings INTERFACE -Wall -Wextra -Wpedantic -Werror)

add_library(domain STATIC
    src/domain/game.cpp
)

target_include_directories(domain PUBLIC src)
target_link_libraries(domain PRIVATE warnings)

add_subdirectory(src/presentation)

add_executable(blackjack++ main.cpp src/app.cpp)

target_include_directories(blackjack++ PRIVATE src)
target_compile_definitions(blackjack++ PRIVATE SDL_MAIN_USE_CALLBACKS=1)
target_link_libraries(blackjack++ PRIVATE presentation warnings)

enable_testing()
add_executable(unit_tests
    src/domain/card_test.cpp
    src/domain/deck_test.cpp
    src/domain/hand_test.cpp
    src/domain/player_test.cpp
    src/domain/dealer_test.cpp
    src/domain/game_test.cpp
    src/domain/game_event_test.cpp
    src/domain/game_actions_test.cpp
    src/domain/game_outcome_test.cpp
    src/presentation/cursor_manager_test.cpp
    src/presentation/components/button/button_test.cpp
    src/presentation/views/table_view/table_display_test.cpp
)

target_include_directories(unit_tests PRIVATE src)
target_link_libraries(unit_tests PRIVATE domain presentation warnings GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(unit_tests WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
