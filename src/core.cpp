#include "includes/core.hpp"
#include "includes/components.hpp"
#include <raylib.h>
#include <iostream>

std::unique_ptr<ECS> ecs;
int blockWidth = 32;
int blockHeight = 32;
std::vector<std::vector<Entity>> grid = {};

void GameCore::InitGame()
{
    InitWindow(SCREEN_WIDTH_MIN, SCREEN_HEIGHT_MIN, SCREEN_NAME);
    SetTargetFPS(60);

    ecs = std::make_unique<ECS>();

    for (int y = 0; y < SCREEN_HEIGHT_MIN / blockHeight; ++y)
    {
        std::vector<Entity> row;
        for (int x = 0; x < SCREEN_WIDTH_MIN / blockWidth; ++x)
        {
            Entity e = ecs->CreateEntity();
            Vector2 position = Vector2{static_cast<float>(x * blockWidth), static_cast<float>(y * blockHeight)};
            ecs->AddComponent(e, PositionComponent{position});
            ecs->AddComponent(e, RectangleComponent{Rectangle{position.x, position.y, static_cast<float>(blockWidth), static_cast<float>(blockHeight)}});

            static const std::vector<Color> colors = {
                BLUE,
                RED,
                GREEN,
                YELLOW,
                BLACK,
                ORANGE};
            auto randomVal = static_cast<int>(GetRandomValue(0, 5));
            Color chosenColor = colors[randomVal];
            ecs->AddComponent(e, ColorComponent{chosenColor});
            row.push_back(e);
        }
        grid.push_back(row);
    }

    mousePosition = GetMousePosition();

    Loop();
}

void GameCore::Loop()
{
    while (!WindowShouldClose())
    {
        mousePosition = GetMousePosition();

        BeginDrawing();
        ClearBackground(RAYWHITE);

        CreateBlockGrid(*ecs, SCREEN_WIDTH_MIN, SCREEN_HEIGHT_MIN, 32, 32, grid);

        DrawRectangle(5, 5, 120, 40, RED);
        DrawText(("Points: " + std::to_string(points)).c_str(), 10, 10, 20, WHITE);

        EndDrawing();
    }
    CloseWindow();
}