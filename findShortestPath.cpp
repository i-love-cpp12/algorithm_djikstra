#include"findShortestPath.hpp"
#include<queue>
#include<map>
#include<stdexcept>
#include<limits>
#include"raymath.h"
#include<algorithm>

std::vector<const Node *> FindShortestPath::find(const Node* start, const Node* end, int *distanceOut)
{
    constexpr float INF = std::numeric_limits<float>().infinity();

    if(!start || !end) throw std::runtime_error("Start and End must be provided");

    std::map<const Node*, NodeStatus> status;

    auto cmp = [&status](const Node* n1, const Node* n2) -> bool {
        return status[n1].bestDistanceFromStart > status[n2].bestDistanceFromStart;
    };

    std::priority_queue<const Node*, std::vector<const Node*>, decltype(cmp)> q(cmp);

    status[start] = NodeStatus{.visited = false, .bestDistanceFromStart = 0.0f, .bestNeighbour = nullptr};
    q.push(start);

    while (!q.empty())
    {
        const Node* curr = q.top();
        q.pop();

        NodeStatus& currStatus = status[curr];

        if(currStatus.visited) continue;

        if(curr == end) break;

        currStatus.visited = true;

        for(const Node* neighbour : curr->getConnected())
        {
            if(status.find(neighbour) == status.end())
                status[neighbour] = NodeStatus{.visited = false, .bestDistanceFromStart = INF, .bestNeighbour = curr};
            NodeStatus& neighbourStatus = status[neighbour];

            const float potencialDistance = currStatus.bestDistanceFromStart + Vector2Distance(curr->position, neighbour->position);

            if(neighbourStatus.bestDistanceFromStart > potencialDistance)
            {
                neighbourStatus.bestDistanceFromStart = potencialDistance;
                neighbourStatus.bestNeighbour = curr;
                q.push(neighbour);
            }
        }
    }
    
    NodeStatus& endStatus = status[end];
    if(distanceOut)
        *distanceOut = endStatus.bestDistanceFromStart;

    std::vector<const Node *> result;
    result.reserve(status.size());

    result.push_back(end);

    NodeStatus* node = &endStatus;

    while(node->bestNeighbour)
    {
        result.push_back(node->bestNeighbour);
        node = &status[node->bestNeighbour];
    }

    std::reverse(result.begin(), result.end());

    return result;
}