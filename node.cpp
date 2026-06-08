#include "node.hpp"

Node::Node(const Vector2 &position): position(position), connected() {}

Node::Node(const Vector2& position, const std::vector<const Node*>& connected): position(position), connected(connected) {}

void Node::addConnection(const Node* node)
{
    connected.emplace_back(node);
}

std::vector<const Node*> Node::getConnected() const
{
    return connected;
}
