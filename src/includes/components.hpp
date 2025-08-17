#pragma once
#include "raylib.h"

struct PositionComponent
{
    Vector2 position;
};
struct VelocityComponent
{
    Vector2 velocity;
};
struct RectangleComponent
{
    Rectangle rect;
};
struct ColorComponent
{
    Color color;
};
struct HealthComponent
{
    int health;
};
struct KartTag
{
};
struct ObstacleTag
{
};
struct CollisionComponent
{
    bool collided = false;
};
struct Camera2DComponent
{
    Camera2D camera;
};