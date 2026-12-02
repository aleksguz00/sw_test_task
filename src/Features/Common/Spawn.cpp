#include "Features/Common/Spawn.hpp"

#include <utility>

#include "Core/Events/EventBus.hpp"
#include "Core/World/Entity.hpp"
#include "Core/World/World.hpp"
#include "Features/Common/Components/Health.hpp"

#include <IO/Events/UnitSpawned.hpp>

namespace sw::features {

    core::Entity& spawnUnit(core::World& world, core::EventBus& events, std::unique_ptr<core::Entity> unit, const std::string& unitType) {
        core::Entity& entity = world.addEntity(std::move(unit));

        // A unit spawned with HP 0 follows the general rule: it disappears before the next tick.
        const auto* health = entity.getComponents().get<Health>();
        if (health && health->hp == 0) {
            entity.markForRemoval();
        }

        const core::Position position = entity.getPosition();
        events.publish(io::UnitSpawned{
            .unitId = entity.getId(),
            .unitType = unitType,
            .x = static_cast<uint32_t>(position.x),
            .y = static_cast<uint32_t>(position.y),
        });

        return entity;
    }
}
