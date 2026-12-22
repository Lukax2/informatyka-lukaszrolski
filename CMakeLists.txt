cmake_minimum_required(VERSION 3.22)
project(Arkanoid CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

# Logika gry: wspolna dla gry i testow
add_library(logika
    gra.cpp
    stanGry.cpp
    wyniki.cpp
    paletka.cpp
    pilka.cpp
    kolizje.cpp
    klocek.cpp
    specjalnyKlocek.cpp
    menu.cpp
)
target_include_directories(logika PUBLIC ${CMAKE_SOURCE_DIR})
target_link_libraries(logika PUBLIC SFML::Graphics SFML::Window SFML::System)

# Gra (arkanoid.exe trafia do folderu projektu, obok czcionki)
add_executable(arkanoid main.cpp sterowanie.cpp)
target_link_libraries(arkanoid PRIVATE logika)
set_target_properties(arkanoid PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

# Testy jednostkowe
enable_testing()
add_executable(testy testy/testy.cpp)
target_link_libraries(testy PRIVATE logika)
file(COPY arial.ttf DESTINATION ${CMAKE_BINARY_DIR})
get_filename_component(KOMPILATOR_BIN ${CMAKE_CXX_COMPILER} DIRECTORY)

set(LISTA_TESTOW
    pilka_ruch
    pilka_sciany
    pilka_spadla
    paletka_ruch
    paletka_granice
    klocek_trafienie
    klocek_zloty
    kolizja_paletka
    kolizja_klocek
    gra_nowa
    gra_aktualizacja
    gra_zapis_i_odczyt
    gra_koniec
    menu_nawigacja
    stan_gry_plik
    wyniki_plik
)

# Kazdy test uruchamiany osobno: blad jednego nie zatrzymuje pozostalych
foreach(nazwa ${LISTA_TESTOW})
    add_test(NAME ${nazwa} COMMAND testy ${nazwa} WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
    set_tests_properties(${nazwa} PROPERTIES
        ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:${KOMPILATOR_BIN}")
endforeach()