#pragma once
#include <memory>

class Entity;

class Component
{
public:
    virtual ~Component() = default;
    virtual void Update(Entity *owner) {}
    virtual void Draw(Entity *owner) {}
};