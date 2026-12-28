# The online version of Conquer Chess (R39), built with Emscripten:
#
#   emcmake cmake -S web -B build/web -DCMAKE_BUILD_TYPE=Release
#   cmake --build build/web
#
# This creates conquer_chess_web.js and conquer_chess_web.wasm,
# which the web page in docs/play uses.
# These are built by a CI script: the repository holds no WebAssembly code (R39.2)
cmake_minimum_required(VERSION 3.18)
project(conquer_chess_web LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# The same libraries, at the same fixed commits, as in ../CMakeLists.txt (R2.9)
FetchContent_Declare(
  magic_enum
  GIT_REPOSITORY https://github.com/Neargye/magic_enum.git
  GIT_TAG        e55b9b54d5cf61f8e117cafb17846d7d742dd3b4 # v0.9.5, a fixed commit (R2.9)
)
FetchContent_MakeAvailable(magic_enum)

FetchContent_Declare(
  chess-library
  GIT_REPOSITORY https://github.com/richelbilderbeek/chess-library.git
  GIT_TAG        922e85e7bb04eed13a305648eb45b07067f5b4a5 # master on 2026-12-25, a fixed commit (R2.9)
)
FetchContent_MakeAvailable(chess-library)

# R39.3: the same game logic as the downloadable game.
# The files that need SFML, such as those that draw or play sounds, are left out:
# SFML cannot be compiled to WebAssembly
set(CC_SRC ${CMAKE_CURRENT_SOURCE_DIR}/../src)
file(GLOB WEB_SRC "${CC_SRC}/*.cpp")
list(REMOVE_ITEM WEB_SRC
  ${CC_SRC}/about.cpp
  ${CC_SRC}/about_view.cpp
  ${CC_SRC}/about_view_layout.cpp
  ${CC_SRC}/artwork_textures.cpp
  ${CC_SRC}/board_game_textures.cpp
  ${CC_SRC}/cc_cli_options.cpp
  ${CC_SRC}/clock_view.cpp
  ${CC_SRC}/controls_bar.cpp
  ${CC_SRC}/controls_view.cpp
  ${CC_SRC}/controls_view_item.cpp
  ${CC_SRC}/controls_view_layout.cpp
  ${CC_SRC}/diagnostics_file.cpp
  ${CC_SRC}/draw.cpp
  ${CC_SRC}/draw_board.cpp
  ${CC_SRC}/end_of_game.cpp
  ${CC_SRC}/fonts.cpp
  ${CC_SRC}/fps_clock.cpp
  ${CC_SRC}/game_log.cpp
  ${CC_SRC}/game_resources.cpp
  ${CC_SRC}/game_statistics_widget.cpp
  ${CC_SRC}/game_view.cpp
  ${CC_SRC}/input_prompt_textures.cpp
  ${CC_SRC}/key_bindings.cpp
  ${CC_SRC}/loading_screen_fonts.cpp
  ${CC_SRC}/loading_screen_songs.cpp
  ${CC_SRC}/loading_screen_textures.cpp
  ${CC_SRC}/loading_view.cpp
  ${CC_SRC}/lobby_menu_textures.cpp
  ${CC_SRC}/lobby_view.cpp
  ${CC_SRC}/main.cpp
  ${CC_SRC}/main_window.cpp
  ${CC_SRC}/menu_view.cpp
  ${CC_SRC}/misc_textures.cpp
  ${CC_SRC}/mouse_bindings.cpp
  ${CC_SRC}/options_controls_textures.cpp
  ${CC_SRC}/options_laws_textures.cpp
  ${CC_SRC}/options_menu_view.cpp
  ${CC_SRC}/options_video_and_audio_textures.cpp
  ${CC_SRC}/physical_controller.cpp
  ${CC_SRC}/physical_controller_textures.cpp
  ${CC_SRC}/physical_controllers.cpp
  ${CC_SRC}/piece_action_textures.cpp
  ${CC_SRC}/piece_portrait_textures.cpp
  ${CC_SRC}/piece_textures.cpp
  ${CC_SRC}/render_window.cpp
  ${CC_SRC}/replay_view.cpp
  ${CC_SRC}/settings.cpp
  ${CC_SRC}/sfml_helper.cpp
  ${CC_SRC}/sleep_scheduler.cpp
  ${CC_SRC}/songs.cpp
  ${CC_SRC}/sound_effects.cpp
  ${CC_SRC}/stub_view.cpp
  ${CC_SRC}/test_requirements.cpp
  ${CC_SRC}/textures.cpp
  ${CC_SRC}/themba_textures.cpp
  ${CC_SRC}/view.cpp
)

add_executable(conquer_chess_web
  ${WEB_SRC}
  ${CMAKE_CURRENT_SOURCE_DIR}/web_api.cpp
)

target_include_directories(conquer_chess_web PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/../include
  ${magic_enum_SOURCE_DIR}/include
  ${chess-library_SOURCE_DIR}/include
)

# LOGIC_ONLY: no window (R2.14). NDEBUG: no tests, no asserts
target_compile_definitions(conquer_chess_web PRIVATE LOGIC_ONLY NDEBUG)

if(EMSCRIPTEN)
  target_link_options(conquer_chess_web PRIVATE
    "-sEXPORTED_FUNCTIONS=['_cc_new_game','_cc_tick','_cc_do_action','_cc_get_state','_cc_get_targets']"
    "-sEXPORTED_RUNTIME_METHODS=['ccall','cwrap']"
    "-sMODULARIZE=1"
    "-sEXPORT_NAME=createConquerChess"
    "-sALLOW_MEMORY_GROWTH=1"
    "-sENVIRONMENT=web,node"
  )
endif()
