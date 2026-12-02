#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <unordered_map>
#include <vector>

#include "Core/Math/Position.hpp"
#include "Core/World/Entity.hpp"
#include "Core/World/Grid.hpp"

namespace sw::core {

    class World {
    
    public:
        
        using EntityFilter = std::function<bool(const Entity&)>;

        void createMap(uint32_t width, uint32_t height);

        [[nodiscard]] bool hasMap() const { return m_Grid.has_value(); }
        [[nodiscard]] const Grid& getGrid() const;

        Entity& addEntity(std::unique_ptr<Entity> entity);

        [[nodiscard]] Entity* findEntity(EntityId id);
        [[nodiscard]] const Entity* findEntity(EntityId id) const;

        [[nodiscard]] std::vector<EntityId> getEntityIds() const;
        [[nodiscard]] size_t getEntityCount() const { return m_Entities.size(); }

        bool moveEntity(Entity& entity, Position destination);

        [[nodiscard]] std::vector<Entity*> findEntities(const EntityFilter& filter);
        [[nodiscard]] std::vector <Entity*> findEntitiesInRange(Position center, uint32_t minDistance, uint32_t maxDistance, const EntityFilter& filter);

        std::vector<EntityId> removeMarkedEntities();

    private:
        
        [[nodiscard]] Grid& getMutableGrid();

        std::optional<Grid> m_Grid;
        std::vector<std::unique_ptr<Entity>> m_Entities;
        std::unordered_map<EntityId, Entity*> m_EntitiesById;
    };
}
