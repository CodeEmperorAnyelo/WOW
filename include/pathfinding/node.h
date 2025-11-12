#pragma once

#include <vector>
#include <cmath>
#include <memory>
#include <algorithm>

namespace pathfinding {

struct Point {
    float x, y, z;
    
    Point(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}
    
    float distance(const Point& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float dz = z - other.z;
        return std::sqrt(dx*dx + dy*dy + dz*dz);
    }
    
    bool operator==(const Point& other) const {
        return std::abs(x - other.x) < 0.01f && 
               std::abs(y - other.y) < 0.01f && 
               std::abs(z - other.z) < 0.01f;
    }
};

class Node {
public:
    Node(const Point& position, int id);
    
    const Point& getPosition() const { return position_; }
    int getId() const { return id_; }
    
    void addNeighbor(std::shared_ptr<Node> neighbor);
    const std::vector<std::shared_ptr<Node>>& getNeighbors() const { return neighbors_; }
    
    bool isWalkable() const { return walkable_; }
    void setWalkable(bool walkable) { walkable_ = walkable; }
    
private:
    Point position_;
    int id_;
    std::vector<std::shared_ptr<Node>> neighbors_;
    bool walkable_ = true;
};

} // namespace pathfinding

