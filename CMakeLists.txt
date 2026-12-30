cmake_minimum_required(VERSION 3.18)
project(conquer-chess VERSION 0.30.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# -------------------------------------------------------------------
# Options
# -------------------------------------------------------------------
# R2.14: build the game logic and the tests only,
# without a window and without Qt, as qmake does with 'DEFINES+=LOGIC_ONLY'
option(CONQUER_CHESS_LOGIC_ONLY "Build the game logic and its tests only" OFF)

# Measure the code coverage (R2.4), for GCC and Clang
option(CONQUER_CHESS_COVERAGE "Measure the code coverage" OFF)

# R2.6: no compiler warnings
option(CONQUER_CHESS_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

# R5: measure the run-time speed profile with gprof, for GCC
option(CONQUER_CHESS_PROFILE "Measure the run-time speed profile with gprof" OFF)

# R44.2: build for Steam, with Steam achievements, using the Steamworks SDK.
# The Steamworks SDK is in a private repository (R44.3):
# set STEAMWORKS_SDK_DIR to its 'sdk' folder
option(CONQUER_CHESS_STEAM "Build for Steam, with the Steamworks SDK" OFF)
set(STEAMWORKS_SDK_DIR "" CACHE PATH "The 'sdk' folder of the Steamworks SDK")

# -------------------------------------------------------------------
# Dependencies via FetchContent
# -------------------------------------------------------------------
include(FetchContent)

# magic_enum (header-only)
FetchContent_Declare(
  magic_enum
  GIT_REPOSITORY https://github.com/Neargye/magic_enum.git
  GIT_TAG        e55b9b54d5cf61f8e117cafb17846d7d742dd3b4 # v0.9.5, a fixed commit (R2.9)
)
FetchContent_MakeAvailable(magic_enum)

# chess-library
FetchContent_Declare(
  chess-library
  GIT_REPOSITORY https://github.com/richelbilderbeek/chess-library.git
  GIT_TAG        922e85e7bb04eed13a305648eb45b07067f5b4a5 # master on 2026-12-25, a fixed commit (R2.9)
)
FetchContent_MakeAvailable(chess-library)

# SFGraphing, ported to SFML 3
set(ENABLE_SAMPLE OFF CACHE BOOL "Do not build the SFGraphing sample" FORCE)
FetchContent_Declare(
  SFGraphing
  GIT_REPOSITORY https://github.com/richelbilderbeek/SFGraphing.git
  GIT_TAG        607141e3b88ab4ca8d3beea07a29e6960f1574e3 # patch-1, a fixed commit (R2.9)
  # Until richelbilderbeek/SFGraphing has the SFML 3 port
  PATCH_COMMAND ${CMAKE_COMMAND}
    -DPATCH_FILE=${CMAKE_CURRENT_SOURCE_DIR}/patches/sfgraphing/0001-Port-to-SFML-3.patch
    -P ${CMAKE_CURRENT_SOURCE_DIR}/patches/sfgraphing/apply_patch.cmake
  UPDATE_DISCONNECTED TRUE
)
FetchContent_MakeAvailable(SFGraphing)

if(MSVC)
    target_compile_definitions(SFGraphing PUBLIC _USE_MATH_DEFINES)
endif()



# -------------------------------------------------------------------
# vcpkg toolchain (for SFML)
# -------------------------------------------------------------------
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE AND DEFINED ENV{VCPKG_ROOT})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
        CACHE STRING "Vcpkg toolchain file")
endif()

# -------------------------------------------------------------------
# Source files
# -------------------------------------------------------------------
file(GLOB LOCAL_SRC "${CMAKE_SOURCE_DIR}/src/*.cpp")



add_executable(conquer_chess
    ${LOCAL_SRC}
)

# -------------------------------------------------------------------
# Includes
# -------------------------------------------------------------------
target_include_directories(conquer_chess PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${magic_enum_SOURCE_DIR}/include
    ${chess-library_SOURCE_DIR}/include
    ${SFGraphing_SOURCE_DIR}/include
)


target_compile_definitions(conquer_chess PRIVATE
    USE_SFGRAPHING
)
# Tell CMake to use SFML from vcpkg
# Version can be found at https://vcpkg.link/ports/sfml/versions
find_package(SFML 3 COMPONENTS Graphics Audio Network Window System REQUIRED)
target_link_libraries(conquer_chess PRIVATE SFML::System SFML::Window SFML::Graphics SFML::Audio SFML::Network)
if(CONQUER_CHESS_LOGIC_ONLY)
    # R2.14: no window, as qmake does with 'DEFINES+=LOGIC_ONLY'
    target_compile_definitions(conquer_chess PRIVATE LOGIC_ONLY)
endif()

if(NOT MSVC)
    # R2.6: high warning levels, as in game.pro
    target_compile_options(conquer_chess PRIVATE -Wall -Wextra -Wshadow -Wnon-virtual-dtor -pedantic)
    if(CONQUER_CHESS_WARNINGS_AS_ERRORS)
        target_compile_options(conquer_chess PRIVATE -Werror)
    endif()
    if(CONQUER_CHESS_COVERAGE)
        target_compile_options(conquer_chess PRIVATE --coverage)
        target_link_options(conquer_chess PRIVATE --coverage)
    endif()
    if(CONQUER_CHESS_PROFILE)
        target_compile_options(conquer_chess PRIVATE -pg)
        target_link_options(conquer_chess PRIVATE -pg)
    endif()
endif()

# Link SFGraphing as well
target_link_libraries(conquer_chess PRIVATE SFGraphing)

# R44.2: the build for Steam
if(CONQUER_CHESS_STEAM)
    if(NOT EXISTS "${STEAMWORKS_SDK_DIR}/public/steam/steam_api.h")
        message(FATAL_ERROR "STEAMWORKS_SDK_DIR must be the 'sdk' folder of the Steamworks SDK")
    endif()
    target_compile_definitions(conquer_chess PRIVATE CONQUER_CHESS_STEAM)
    target_include_directories(conquer_chess SYSTEM PRIVATE "${STEAMWORKS_SDK_DIR}/public")
    if(WIN32)
        set(STEAM_API_DIR "${STEAMWORKS_SDK_DIR}/redistributable_bin/win64")
        target_link_libraries(conquer_chess PRIVATE "${STEAM_API_DIR}/steam_api64.lib")
        set(STEAM_API_SHARED_LIBRARY "${STEAM_API_DIR}/steam_api64.dll")
    elseif(APPLE)
        set(STEAM_API_SHARED_LIBRARY "${STEAMWORKS_SDK_DIR}/redistributable_bin/osx/libsteam_api.dylib")
        target_link_libraries(conquer_chess PRIVATE "${STEAM_API_SHARED_LIBRARY}")
    else()
        set(STEAM_API_SHARED_LIBRARY "${STEAMWORKS_SDK_DIR}/redistributable_bin/linux64/libsteam_api.so")
        target_link_libraries(conquer_chess PRIVATE "${STEAM_API_SHARED_LIBRARY}")
        # Find libsteam_api.so next to the executable
        set_target_properties(conquer_chess PROPERTIES BUILD_RPATH "$ORIGIN" INSTALL_RPATH "$ORIGIN")
    endif()
    # R44.4: ship the Steam library with the game
    file(COPY "${STEAM_API_SHARED_LIBRARY}" DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
endif()


if(MSVC)
    add_compile_options(/bigobj)
else()
    add_compile_options(-Wa,-mbig-obj)
endif()

# Resources
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/resources DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

# Install target
install(TARGETS conquer_chess
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
