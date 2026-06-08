#pragma once

#include"raylib.h"
#include"raymath.h"
#include"node.hpp"
#include<vector>
#include<memory>
#include<iostream>

class Simulation
{
    public:
        Simulation(const Rectangle& range = {-5, -5, 10, 10}, size_t ammountOfPoints = 20);

        void draw();
        void update();
    private:
        size_t ammountOfPoints;
        Rectangle range;
        std::vector<std::unique_ptr<Node>> points;
        std::vector<const Node*> rawPoints;
        std::vector<const Node*> shortestPath;

        std::vector<std::unique_ptr<Node>> generateRandomPoints(const size_t ammount = 10, const Rectangle& range = {-5, -5, 10, 10}) const;
        void connectNearest(std::vector<std::unique_ptr<Node>>& points);

        void drawPoints(const std::vector<const Node*>& graph, const Vector2& position = {0, 0}, float spread = 1.0f, Color color = BLUE) const;
        void drawPointsPath(const std::vector<const Node*>& graph, const Vector2& position = {0, 0}, float spread = 1.0f, Color color = BLUE) const;
};