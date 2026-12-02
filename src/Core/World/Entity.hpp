#pragma once

#include "Core/Components/Components.hpp"
#include "Core/Math/Position.hpp"

#include <cstdint>

namespace sw::core {

    using EntityId = uint32_t;

    class World;

    class Entity {

    public:

        Entity(EntityId id, Position position)
            : m_Id(id), m_Position(position) {}

        Entity(const Entity&) = delete;
        Entity& operator=(const Entity&) = delete;

        Entity(Entity&&) = default;
        Entity& operator=(Entity&&) = default;

        [[nodiscard]] EntityId getId() const { return m_Id; }
        [[nodiscard]] Position getPosition() const { return m_Position; }

        [[nodiscard]] Components& getComponents() { return m_Components; }
        [[nodiscard]] const Components& getComponents() const { return m_Components; }

        void markForRemoval() { m_PendingRemoval = true; }
        [[nodiscard]] bool isPendingRemoval() const { return m_PendingRemoval; }

    private:
    
        // World changes the position
        friend class World;

        EntityId m_Id;
        Position m_Position;
        Components m_Components;
        bool m_PendingRemoval = false;
    };
}
