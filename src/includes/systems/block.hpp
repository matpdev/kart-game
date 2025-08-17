#pragma once

#include "raylib.h"
#include "../ecs.hpp"
#include "../components.hpp"
#include "../defines.hpp"

void CreateBlockGrid(ECS &ecs, int screenWidth, int screenHeight, int blockWidth, int blockHeight, std::vector<std::vector<Entity>> &grid);

struct Match
{
    std::vector<std::pair<int, int>> positions;
};

std::vector<Match> FindMatches(ECS &ecs, const std::vector<std::vector<Entity>> &grid, int clickedY, int clickedX);

void CrushMatches(ECS &ecs, std::vector<std::vector<Entity>> &grid, const std::vector<Match> &matches);

void DropBlocks(ECS &ecs, std::vector<std::vector<Entity>> &grid);

std::vector<Match> FindBorderMatches(ECS &ecs, const std::vector<std::vector<Entity>> &grid, int clickedY, int clickedX);

void FloodFillSameColor(ECS &ecs, const std::vector<std::vector<Entity>> &grid,
                        int y, int x, Color baseColor,
                        std::vector<std::pair<int, int>> &result,
                        std::vector<std::vector<bool>> &visited);

std::vector<Match> FindConnectedColorGroup(ECS &ecs, const std::vector<std::vector<Entity>> &grid, int clickedY, int clickedX);