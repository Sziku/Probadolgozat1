cmake_minimum_required(VERSION 3.16)
project(Probadolgozat C)
set(CMAKE_C_STANDARD 11)

find_package(PkgConfig REQUIRED)
pkg_check_modules(CMOCKA REQUIRED cmocka)

# Közös kód könyvtárban
add_library(feladatok STATIC
        Probadolgozat_1/feladat_1.c
        Probadolgozat_1/feladat_2.c
        Probadolgozat_1/feladat_3.c
        Probadolgozat_1/feladat_4.c
        Probadolgozat_1/feladat_5.c
        Probadolgozat_1/feladatok.h
)
target_include_directories(feladatok PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(Probadolgozat_1
        Probadolgozat_1/tesztek.c
)
target_include_directories(Probadolgozat_1 PRIVATE ${CMOCKA_INCLUDE_DIRS})
target_link_libraries(Probadolgozat_1 PRIVATE feladatok ${CMOCKA_LIBRARIES})
target_link_directories(Probadolgozat_1 PRIVATE ${CMOCKA_LIBRARY_DIRS})
target_link_libraries(Probadolgozat_1 PRIVATE m)
