# Tests opcionales - requiere Google Test
# Para habilitar: cmake -DBUILD_TESTS=ON ..

if(BUILD_TESTS)
    find_package(GTest QUIET)
    
    if(GTest_FOUND)
        enable_testing()
        
        add_executable(test_pathfinding
            test_pathfinding.cpp
            ../src/pathfinding/astar.cpp
            ../src/pathfinding/node.cpp
        )
        
        target_include_directories(test_pathfinding PRIVATE ../include)
        target_link_libraries(test_pathfinding GTest::GTest GTest::Main)
        
        add_test(NAME PathfindingTest COMMAND test_pathfinding)
    else()
        message(STATUS "Google Test no encontrado. Los tests están deshabilitados.")
    endif()
endif()

