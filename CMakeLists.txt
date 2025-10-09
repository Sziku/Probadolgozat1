cmake_minimum_required(VERSION 3.16)
project(Probadolgozat C)
set(CMAKE_C_STANDARD 11)

find_package(PkgConfig REQUIRED)

add_executable(
        f1 Probadolgozat_1/feladat_1.c
)
add_executable(
        f2 Probadolgozat_1/feladat_2.c
)
add_executable(
        f3 Probadolgozat_1/feladat_3.c
)
add_executable(
        f4 Probadolgozat_1/feladat_4.c
)
add_executable(
        f5 Probadolgozat_1/feladat_5.c
)

target_link_libraries(f3 PRIVATE m)
target_compile_features(f3 PRIVATE c_std_99)
