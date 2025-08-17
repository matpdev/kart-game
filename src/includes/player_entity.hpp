#pragma once
#include "entity_base.hpp"
#include "raylib.h"

class PositionComponent : public Component {
public:
    Vector2 position;
    PositionComponent(Vector2 pos) : position(pos) {}
};

class RectangleComponent : public Component {
public:
    Rectangle rect;
    RectangleComponent(Rectangle r) : rect(r) {}
    void Draw(Entity* owner) override {
        auto pos = owner->GetComponent<PositionComponent>();
        if (pos)
        {
            Rectangle drawRect = rect;
            drawRect.x = pos->position.x;
            drawRect.y = pos->position.y;
            DrawRectangleRec(drawRect, BLUE);
        }
    }
};

class PlayerEntity : public Entity {
public:
    PlayerEntity() {
        AddComponent<PositionComponent>(Vector2{100, 100});
        AddComponent<RectangleComponent>(Rectangle{100, 100, 32, 32});
    }

    void Update() override {
        auto pos = GetComponent<PositionComponent>();
        if (pos) {
            if (IsKeyDown(KEY_LEFT)) pos->position.x -= 2.0f;
            if (IsKeyDown(KEY_RIGHT)) pos->position.x += 2.0f;
            if (IsKeyDown(KEY_UP)) pos->position.y -= 2.0f;
            if (IsKeyDown(KEY_DOWN)) pos->position.y += 2.0f;
        }
        Entity::Update();
    }
};