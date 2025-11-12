#include "pathfinding/astar.h"
#include <algorithm>
#include <limits>

namespace pathfinding {

AStar::AStar() {
}

std::vector<Point> AStar::findPath(
    std::shared_ptr<Node> start,
    std::shared_ptr<Node> goal) {
    
    if (!start || !goal) {
        return {};
    }
    
    if (start == goal) {
        return {start->getPosition()};
    }
    
    // Estructuras para A*
    std::priority_queue<PathNode, std::vector<PathNode>, std::greater<PathNode>> open_set;
    std::unordered_map<int, std::shared_ptr<PathNode>> all_nodes;
    std::unordered_set<int> closed_set;
    
    // Nodo inicial
    auto start_path_node = std::make_shared<PathNode>();
    start_path_node->node = start;
    start_path_node->g_cost = 0.0f;
    start_path_node->h_cost = heuristic(start, goal);
    start_path_node->parent = nullptr;
    
    all_nodes[start->getId()] = start_path_node;
    open_set.push(*start_path_node);
    
    while (!open_set.empty()) {
        PathNode current = open_set.top();
        open_set.pop();
        
        int current_id = current.node->getId();
        
        // Si ya procesamos este nodo con mejor costo, lo saltamos
        if (closed_set.find(current_id) != closed_set.end()) {
            continue;
        }
        
        closed_set.insert(current_id);
        
        // Si llegamos al objetivo, reconstruimos el camino
        if (current.node == goal) {
            auto path_nodes = reconstructPath(all_nodes[current_id]);
            std::vector<Point> path;
            for (const auto& path_node : path_nodes) {
                path.push_back(path_node->node->getPosition());
            }
            return path;
        }
        
        // Exploramos los vecinos
        for (auto& neighbor : current.node->getNeighbors()) {
            if (!neighbor->isWalkable()) {
                continue;
            }
            
            int neighbor_id = neighbor->getId();
            
            if (closed_set.find(neighbor_id) != closed_set.end()) {
                continue;
            }
            
            float tentative_g = current.g_cost + 
                               current.node->getPosition().distance(neighbor->getPosition());
            
            std::shared_ptr<PathNode> neighbor_path_node;
            
            if (all_nodes.find(neighbor_id) == all_nodes.end()) {
                neighbor_path_node = std::make_shared<PathNode>();
                neighbor_path_node->node = neighbor;
                all_nodes[neighbor_id] = neighbor_path_node;
            } else {
                neighbor_path_node = all_nodes[neighbor_id];
                
                // Si ya encontramos un camino mejor, lo saltamos
                if (tentative_g >= neighbor_path_node->g_cost) {
                    continue;
                }
            }
            
            neighbor_path_node->g_cost = tentative_g;
            neighbor_path_node->h_cost = heuristic(neighbor, goal);
            neighbor_path_node->parent = all_nodes[current_id];
            
            open_set.push(*neighbor_path_node);
        }
    }
    
    // No se encontró camino
    return {};
}

float AStar::heuristic(std::shared_ptr<Node> a, std::shared_ptr<Node> b) {
    if (!a || !b) {
        return std::numeric_limits<float>::max();
    }
    return a->getPosition().distance(b->getPosition());
}

std::vector<std::shared_ptr<PathNode>> AStar::reconstructPath(
    std::shared_ptr<PathNode> goal) {
    
    std::vector<std::shared_ptr<PathNode>> path;
    std::shared_ptr<PathNode> current = goal;
    
    while (current) {
        path.push_back(current);
        current = current->parent;
    }
    
    std::reverse(path.begin(), path.end());
    
    return path;
}

} // namespace pathfinding

