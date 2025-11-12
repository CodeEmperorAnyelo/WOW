#pragma once

#include "node.h"
#include <vector>
#include <memory>
#include <queue>
#include <unordered_map>
#include <unordered_set>

namespace pathfinding {

struct PathNode {
    std::shared_ptr<Node> node;
    float g_cost;  // Costo desde el inicio
    float h_cost;  // Heurística (distancia al objetivo)
    float f_cost() const { return g_cost + h_cost; }
    std::shared_ptr<PathNode> parent;
    
    bool operator>(const PathNode& other) const {
        return f_cost() > other.f_cost();
    }
};

class AStar {
public:
    AStar();
    
    // Encuentra el camino más corto entre dos nodos usando A*
    std::vector<Point> findPath(
        std::shared_ptr<Node> start,
        std::shared_ptr<Node> goal
    );
    
    // Calcula la distancia heurística entre dos nodos
    static float heuristic(
        std::shared_ptr<Node> a,
        std::shared_ptr<Node> b
    );
    
private:
    std::vector<std::shared_ptr<PathNode>> reconstructPath(
        std::shared_ptr<PathNode> goal
    );
};

} // namespace pathfinding

