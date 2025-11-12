#include "pathfinding/node.h"

namespace pathfinding {

Node::Node(const Point& position, int id)
    : position_(position), id_(id) {
}

void Node::addNeighbor(std::shared_ptr<Node> neighbor) {
    if (neighbor) {
        neighbors_.push_back(neighbor);
    }
}

} // namespace pathfinding

