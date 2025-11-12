#include <gtest/gtest.h>
#include "pathfinding/node.h"
#include "pathfinding/astar.h"

// Tests básicos para el algoritmo A*
// Estos tests demuestran cómo verificar el correcto funcionamiento del pathfinding

TEST(PathfindingTest, SimplePath) {
    auto start = std::make_shared<pathfinding::Node>(pathfinding::Point(0, 0, 0), 0);
    auto end = std::make_shared<pathfinding::Node>(pathfinding::Point(10, 0, 0), 1);
    
    start->addNeighbor(end);
    end->addNeighbor(start);
    
    pathfinding::AStar astar;
    auto path = astar.findPath(start, end);
    
    ASSERT_FALSE(path.empty());
    EXPECT_EQ(path.size(), 2);
}

TEST(PathfindingTest, NoPath) {
    auto start = std::make_shared<pathfinding::Node>(pathfinding::Point(0, 0, 0), 0);
    auto end = std::make_shared<pathfinding::Node>(pathfinding::Point(10, 0, 0), 1);
    
    // No conectar los nodos
    
    pathfinding::AStar astar;
    auto path = astar.findPath(start, end);
    
    EXPECT_TRUE(path.empty());
}

TEST(PathfindingTest, SameNode) {
    auto node = std::make_shared<pathfinding::Node>(pathfinding::Point(0, 0, 0), 0);
    
    pathfinding::AStar astar;
    auto path = astar.findPath(node, node);
    
    ASSERT_FALSE(path.empty());
    EXPECT_EQ(path.size(), 1);
}

