#include "simulation.hpp"
#include "findShortestPath.hpp"
Simulation::Simulation(const Rectangle& range, size_t ammountOfPoints):
    ammountOfPoints(ammountOfPoints), range(range), points(generateRandomPoints(ammountOfPoints, range))
{
    connectNearest(points);
    rawPoints.reserve(points.size());
    for(const auto& point : points)
    {
        rawPoints.push_back(point.get());
    }
    shortestPath = FindShortestPath::find(points.begin()->get(), (points.end() - 1)->get());
}

void Simulation::draw()
{
    ClearBackground(WHITE);
    drawPoints(rawPoints, {(float)(GetScreenWidth() / 2), (float)(GetScreenHeight() / 2)}, GetScreenWidth() / 20);
    drawPointsPath(shortestPath, {(float)(GetScreenWidth() / 2), (float)(GetScreenHeight() / 2)}, GetScreenWidth() / 20, RED);
}

void Simulation::update()
{
}

std::vector<std::unique_ptr<Node>> Simulation::generateRandomPoints(const size_t ammount, const Rectangle& range) const
{
    auto exists = [](const std::vector<std::unique_ptr<Node>>& array, const Vector2& pos) -> bool
    {
        for(const auto& item : array)
            if(item->position == pos) return true;
        return false;
    };
    std::vector<std::unique_ptr<Node>> result;
    result.reserve(ammount);

    for(size_t i = 0; i < ammount; ++i)
    {
        Vector2 pos;
        do
        {    
            pos = {
                (float)GetRandomValue(range.x, range.x + range.width),
                (float)GetRandomValue(range.y, range.y + range.height)
            };

        }
        while(exists(result, pos));

        result.emplace_back(std::make_unique<Node>(pos));
        if(i != 0)
        {
            Node* parent = result[GetRandomValue(0, i - 1)].get();
            Node* curr = (*(result.end() - 1)).get();
            curr->addConnection(parent);
            parent->addConnection(curr);
        }
    }
    return result;
}

void Simulation::connectNearest(std::vector<std::unique_ptr<Node>> &points)
{
    for(size_t i = 0; i < points.size(); ++i)
    {
        float nearestDistance = -1.0f;
        int nearestNodeIndex = -1;

        for(size_t j = 0; j < points.size(); ++j)
        {
            if(i == j) continue;

            float distance = Vector2Distance(points[i]->position, points[j]->position);

            if(nearestDistance < 0 || nearestDistance > distance)
            {
                nearestDistance = distance;
                nearestNodeIndex = j;
            }
        }

        points[i]->addConnection(points[nearestNodeIndex].get());
        points[nearestNodeIndex]->addConnection(points[i].get());
    }
}

void Simulation::drawPoints(const std::vector<const Node*>& graph, const Vector2& position, float spread, Color color) const
{
    for(const auto& point : graph)
    {
        if(!point)
        {
            std::cerr<<"Empty point\n";
            continue; 
        }

        DrawCircleV(point->position * spread + position, 5, color);
        for(const auto& neighbour : point->getConnected())
        {
            DrawLineV(point->position * spread + position, neighbour->position * spread + position, color);
        }
    }
}

void Simulation::drawPointsPath(const std::vector<const Node *> &graph, const Vector2 &position, float spread, Color color) const
{
    for(size_t i = 0; i < graph.size(); ++i)
    {
        const Node* point = graph[i];
        if(!point)
        {
            std::cerr<<"Empty point\n";
            continue; 
        }

        DrawCircleV(point->position * spread + position, 5, color);
        if(i < graph.size() - 1)
            DrawLineV(point->position * spread + position, graph[i + 1]->position * spread + position, color);

        if(point == points.begin()->get() || point == (points.end() - 1)->get())
            DrawCircleV(point->position * spread + position, 5, YELLOW);
    }
}