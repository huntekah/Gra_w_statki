cmake_minimum_required(VERSION 3.16)
project(Gra_w_statki LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    src/Artificial_Inteligence.cpp
    src/Silnik.cpp
    src/gra.cpp
    src/kratka.cpp
    src/main.cpp
    src/menu.cpp
    src/odszyfrowywanie.cpp
    src/plansza.cpp
    src/przycisk.cpp
    src/przycisk_img.cpp
    src/przycisk_txt.cpp
    src/statystyka.cpp
    src/wspolrzedna.cpp
    src/zaloga_statku.cpp
)

add_executable(gra_w_statki ${SOURCES})

find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
    pkg_check_modules(ALLEGRO IMPORTED_TARGET
        allegro-5
        allegro_main-5
        allegro_image-5
        allegro_primitives-5
        allegro_font-5
        allegro_ttf-5
        allegro_dialog-5
    )
endif()

if(ALLEGRO_FOUND)
    target_link_libraries(gra_w_statki PRIVATE PkgConfig::ALLEGRO)
else()
    find_package(Allegro CONFIG REQUIRED)
    target_link_libraries(gra_w_statki PRIVATE
        Allegro::allegro
        Allegro::allegro_main
        Allegro::allegro_image
        Allegro::allegro_primitives
        Allegro::allegro_font
        Allegro::allegro_ttf
        Allegro::allegro_dialog
    )
endif()

add_custom_command(TARGET gra_w_statki POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:gra_w_statki>/assets"
)
