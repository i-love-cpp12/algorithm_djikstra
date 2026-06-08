#include"node.hpp"
#include<vector>
struct NodeStatus
{
    bool visited;
    float bestDistanceFromStart;
    const Node* bestNeighbour;
};
class FindShortestPath
{
    public:
        static std::vector<const Node*> find(const Node* start, const Node* end, int *distanceOut = nullptr);
};