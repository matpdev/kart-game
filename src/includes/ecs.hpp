#pragma once
#include <vector>
#include <unordered_map>
#include <typeindex>
#include "memory"
#include "cassert"

using Entity = size_t;

class IComponentArray
{
public:
    virtual ~IComponentArray() = default;
};

template <typename T>
class ComponentArray : public IComponentArray
{
public:
    std::unordered_map<Entity, T> componentMap;

    void InsertData(Entity entity, T component)
    {
        componentMap[entity] = component;
    }

    T &GetData(Entity entity)
    {
        assert(componentMap.find(entity) != componentMap.end() && "Component not found for this entity!");
        return componentMap[entity];
    }

    void RemoveData(Entity entity)
    {
        assert(componentMap.find(entity) != componentMap.end() && "Component not found for this entity!");
        componentMap.erase(entity);
    }
};

class ECS
{
public:
    Entity CreateEntity()
    {
        return nextEntityId++;
    }

    template <typename T>
    void AddComponent(Entity entity, T component)
    {
        GetComponentArray<T>()->InsertData(entity, component);
    }

    template <typename T>
    T &GetComponent(Entity entity)
    {
        return GetComponentArray<T>()->GetData(entity);
    }

private:
    Entity nextEntityId = 0;
    std::unordered_map<std::type_index, std::unique_ptr<IComponentArray>> componentArrays;

    template <typename T>
    ComponentArray<T> *GetComponentArray()
    {
        std::type_index typeIdx = std::type_index(typeid(T));
        if (componentArrays.find(typeIdx) == componentArrays.end())
        {
            componentArrays[typeIdx] = std::make_unique<ComponentArray<T>>();
        }
        return static_cast<ComponentArray<T> *>(componentArrays[typeIdx].get());
    }
};