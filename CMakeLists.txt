cmake_minimum_required(VERSION 3.28.3)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# set(CMAKE_CXX_FLAGS "-std=c++20 -Wall -Wextra -Werror")
set(CMAKE_CXX_FLAGS_DEBUG "-ggdb3")

project(arcade)
set(SFML_DIR "/usr/lib/x86_64-linux-gnu/cmake/SFML")
find_package(Curses REQUIRED)
find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)
find_package(SDL2_ttf REQUIRED)
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(ALLEGRO REQUIRED IMPORTED_TARGET
    allegro-5
    allegro_primitives-5
    allegro_image-5
    allegro_font-5
    allegro_ttf-5
)

add_library(core
    src/DynamicLibrary.cpp
    src/ScoreUtils.cpp
    src/score.cpp
)
target_include_directories(core PUBLIC include)
target_link_libraries(core PUBLIC ${CMAKE_DL_LIBS})
set_target_properties(core PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

add_library(arcade_menu SHARED
    src/games/GameMenuExtern.cpp
)
target_include_directories(arcade_menu PUBLIC include)
target_link_libraries(arcade_menu PRIVATE core)
set_target_properties(arcade_menu PROPERTIES
    PREFIX ""
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib
)

add_library(arcade_minesweeper SHARED
    src/games/Minesweeper.cpp
)
target_include_directories(arcade_minesweeper PUBLIC include)
target_link_libraries(arcade_minesweeper PRIVATE core)
set_target_properties(arcade_minesweeper PROPERTIES
    PREFIX ""
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib
)

add_library(arcade_ncurses SHARED
    src/graphics/Ncurses.cpp
)
target_include_directories(arcade_ncurses PUBLIC include ${CURSES_INCLUDE_DIR})
target_link_libraries(arcade_ncurses PRIVATE ${CURSES_LIBRARIES})
set_target_properties(arcade_ncurses PROPERTIES
    PREFIX ""
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib
)

add_library(arcade_sdl2 SHARED
    src/graphics/SDL2.cpp
)
target_include_directories(arcade_sdl2 PUBLIC include)
target_link_libraries(arcade_sdl2 PRIVATE
    SDL2::SDL2
    SDL2_image::SDL2_image
    SDL2_ttf::SDL2_ttf
)
set_target_properties(arcade_sdl2 PROPERTIES
    PREFIX ""
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib
)

add_library(arcade_sfml SHARED
    src/graphics/SFML.cpp
)
target_include_directories(arcade_sfml PUBLIC include)
target_link_libraries(arcade_sfml PRIVATE sfml-graphics sfml-window sfml-system)
set_target_properties(arcade_sfml PROPERTIES
    PREFIX ""
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib
)

add_library(arcade_allegro5 SHARED
    src/graphics/Allegro5.cpp
)
target_include_directories(arcade_allegro5 PUBLIC include)
target_link_libraries(arcade_allegro5 PRIVATE PkgConfig::ALLEGRO)
set_target_properties(arcade_allegro5 PROPERTIES
    PREFIX ""
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib
)

add_library(arcade_qix SHARED
    src/games/Qix.cpp
)
target_include_directories(arcade_qix PUBLIC include)
target_link_libraries(arcade_qix PRIVATE core)
set_target_properties(arcade_qix PROPERTIES
    PREFIX ""
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib
)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/Engine.cpp
    src/games/GameMenu.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE core)
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}
    ENABLE_EXPORTS ON
)

add_library(arcade_snake SHARED
    src/games/Snake.cpp
)
target_include_directories(arcade_snake PUBLIC include)
target_link_libraries(arcade_snake PRIVATE core)
target_link_options(arcade_snake PRIVATE -Wl,--allow-multiple-definition)
set_target_properties(arcade_snake PROPERTIES
    PREFIX ""
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib
)