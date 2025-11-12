cmake_minimum_required(VERSION 3.15)
project(WoWFarmEducational VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Opciones de compilación según el compilador
if(MSVC)
    # Opciones para Visual Studio/MSVC
    add_compile_options(/W4)
else()
    # Opciones para GCC/Clang
    add_compile_options(-Wall -Wextra)
endif()

# Directorios de inclusión
include_directories(include)

# Fuentes
set(SOURCES
    src/main.cpp
    src/pathfinding/astar.cpp
    src/pathfinding/node.cpp
    src/farming/farm_manager.cpp
    src/inventory/inventory_manager.cpp
    src/utils/random_delay.cpp
    src/utils/logger.cpp
)

# Ejecutable principal
add_executable(${PROJECT_NAME} ${SOURCES})

# Tests (opcional, requiere Google Test)
option(BUILD_TESTS "Build tests" ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

