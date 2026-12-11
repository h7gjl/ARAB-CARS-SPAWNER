cmake_minimum_required(VERSION 3.16)
project(ArabCarsSpawnerCore VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(arab_cars_core
    src/menu_model.cpp
    src/menu_controller.cpp
    src/menu_view_model.cpp
    src/menu_input_command_sink.cpp
    src/menu_runtime_bridge.cpp
    src/vehicle_catalog.cpp
)
target_include_directories(arab_cars_core PUBLIC include)

option(ARAB_CARS_BUILD_TESTS "Build host-side core tests" ON)
if(ARAB_CARS_BUILD_TESTS)
    find_package(Threads REQUIRED)
    enable_testing()

    add_executable(arab_cars_core_tests tests/core_tests.cpp)
    target_link_libraries(arab_cars_core_tests PRIVATE arab_cars_core Threads::Threads)
    add_test(NAME arab_cars_core_tests COMMAND arab_cars_core_tests)

    add_executable(arab_cars_menu_view_model_tests tests/menu_view_model_tests.cpp)
    target_link_libraries(arab_cars_menu_view_model_tests PRIVATE arab_cars_core)
    add_test(NAME arab_cars_menu_view_model_tests COMMAND arab_cars_menu_view_model_tests)

    add_executable(arab_cars_menu_controller_tests tests/menu_controller_tests.cpp)
    target_link_libraries(arab_cars_menu_controller_tests PRIVATE arab_cars_core)
    add_test(NAME arab_cars_menu_controller_tests COMMAND arab_cars_menu_controller_tests)

    add_executable(arab_cars_menu_input_mapper_tests tests/menu_input_mapper_tests.cpp)
    target_link_libraries(arab_cars_menu_input_mapper_tests PRIVATE arab_cars_core)
    add_test(NAME arab_cars_menu_input_mapper_tests COMMAND arab_cars_menu_input_mapper_tests)

    add_executable(arab_cars_menu_runtime_bridge_tests tests/menu_runtime_bridge_tests.cpp)
    target_link_libraries(arab_cars_menu_runtime_bridge_tests PRIVATE arab_cars_core)
    add_test(NAME arab_cars_menu_runtime_bridge_tests COMMAND arab_cars_menu_runtime_bridge_tests)

    add_executable(arab_cars_spawn_contract_tests tests/spawn_contract_tests.cpp)
    target_link_libraries(arab_cars_spawn_contract_tests PRIVATE arab_cars_core)
    add_test(NAME arab_cars_spawn_contract_tests COMMAND arab_cars_spawn_contract_tests)
endif()
