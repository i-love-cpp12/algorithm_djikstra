#pragma once

#include<vector>
#include"raylib.h"
class Node
{
    public:
        const Vector2 position;

        Node(const Vector2& position);
        Node(const Vector2& position, const std::vector<const Node*>& connected);

        void addConnection(const Node* const node);
        std::vector<const Node*> getConnected() const;
    private:
        std::vector<const Node*> connected;
};