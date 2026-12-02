#include "Core/World/World.hpp"

#include <stdexcept>
#include <string>

#include "Core/Components/BlocksCell.hpp"
#include "Core/Math/Position.hpp"
#include "Core/World/Entity.hpp"

namespace sw::core {

    namespace {

        bool isBlockingCell(const Entity& entity) {
            return entity.getComponents().has<BlocksCell>();
        }
    }

    void World::createMap(uint32_t width, uint32_t height) {
        if (m_Grid)         {
            throw std::runtime_error("Map is already created");
        }

        m_Grid.emplace(width, height);
	}

	const Grid& World::getGrid() const {
		if (!m_Grid) {
            throw std::logic_error("World::getGrid. Map is not created");
        }

        return *m_Grid;
	}

	Entity& World::addEntity(std::unique_ptr<Entity> entity) {
		if (!m_Grid) {
            throw std::runtime_error("Cannot add entity. Map is not created");
        }

        const EntityId id = entity->getId();
        const Position position = entity->getPosition();

        if (m_EntitiesById.contains(id)) {
            throw std::runtime_error("Entity with id " + std::to_string(id) + " already exists");
        }
        
        if (!m_Grid->isInBounds(position)) {
            throw std::runtime_error("Entity " + std::to_string(id) + " is out of map bounds");
        }

        if (isBlockingCell(*entity)) {
            if (!m_Grid->isFree(position)) {
                throw std::runtime_error("Entity " + std::to_string(id) + ": cell is occupied");
            }

            m_Grid->occupy(position, id);
        }

        Entity& ref = *entity;
        m_EntitiesById.emplace(id, &ref);
        m_Entities.push_back(std::move(entity));

        return ref;
	}

	Entity* World::findEntity(EntityId id) {
        auto it = m_EntitiesById.find(id);

        return it != m_EntitiesById.end() ? it->second : nullptr;
	}

	const Entity* World::findEntity(EntityId id) const {
        auto it = m_EntitiesById.find(id);

        return it != m_EntitiesById.end() ? it->second : nullptr;
	}

	std::vector<EntityId> World::getEntityIds() const {
        std::vector<EntityId> result;
        result.reserve(m_Entities.size());

        for (const auto& entity : m_Entities) {
            result.push_back(entity->getId());
        }

        return result;
	}

	bool World::moveEntity(Entity& entity, Position destination) {
        Grid& grid = getMutableGrid();

        if (!grid.isInBounds(destination)) {
            return false;
        }

        if (isBlockingCell(entity)) {
            if (!grid.isFree(destination)) {
                return false;
            }

            grid.release(entity.m_Position);
            grid.occupy(destination, entity.getId());
        }

        entity.m_Position = destination;

        return true;
	}

	std::vector<Entity*> World::findEntities(const EntityFilter& filter) {
        std::vector<Entity*> result;

        for (const auto& entity : m_Entities) {
            if (!entity->isPendingRemoval() && filter(*entity)) {
                result.push_back(entity.get());
            }
        }

        return result;
	}

	std::vector<Entity*> World::findEntitiesInRange(
		Position center, uint32_t minDistance, uint32_t maxDistance, const EntityFilter& filter)
	{
		return findEntities([&](const Entity& entity) {
            const uint32_t dist = distance(center, entity.getPosition());

            return dist >= minDistance && dist <= maxDistance && filter(entity);
        });
	}

	std::vector<EntityId> World::removeMarkedEntities() {
        std::vector<EntityId> removed;

        for (const auto& entity : m_Entities) {
            if (!entity->isPendingRemoval()) {
                continue;
            }

            if (isBlockingCell(*entity)) {
                getMutableGrid().release(entity->getPosition());
            }

            m_EntitiesById.erase(entity->getId());

            removed.push_back(entity->getId());
        }

        std::erase_if(m_Entities, [](const auto& entity) { return entity->isPendingRemoval(); });

        return removed;
	}

	Grid& World::getMutableGrid() {
		if (!m_Grid) {
            throw std::logic_error("World::getMutableGrid. Map is not created");
        }

        return *m_Grid;
	}


}

