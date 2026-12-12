cmake_minimum_required(VERSION 3.16)
project(ArabCarsSpawnerCore VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(arab_cars_core
    src/menu_model.cpp
    src/vehicle_catalog.cpp
    src/input_chord.cpp
    src/catalog_loader.cpp
)
target_include_directories(arab_cars_core PUBLIC include PRIVATE third_party/picojson)

option(ARAB_CARS_BUILD_TESTS "Build host-side core tests" ON)
if(ARAB_CARS_BUILD_TESTS)
    enable_testing()
    foreach(t core_tests chord_tests joaat_tests catalog_loader_tests)
        add_executable(arab_cars_${t} tests/${t}.cpp)
        target_include_directories(arab_cars_${t} PRIVATE tests)
        target_link_libraries(arab_cars_${t} PRIVATE arab_cars_core)
        add_test(NAME arab_cars_${t} COMMAND arab_cars_${t})
    endforeach()
endif()
