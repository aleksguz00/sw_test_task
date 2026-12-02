#include "Features/March/March.hpp"

#include <stdexcept>
#include <string>

#include "Core/Events/EventBus.hpp"
#include "Core/World/Entity.hpp"
#include "Core/World/World.hpp"
#include "Features/Common/Components/MarchTarget.hpp"
#include "Features/Common/Components/Movement.hpp"
#include "Features/Common/Spawn.hpp"

#include <IO/Commands/March.hpp>
#include <IO/Events/MarchEnded.hpp>
#include <IO/Events/MarchStarted.hpp>
#include <IO/System/CommandParser.hpp>

namespace sw::features {

    namespace {

        void startMarch(core::World& world, core::EventBus& events, const io::March& command) {
            core::Entity* unit = world.findEntity(command.unitId);
            if (!unit) {
                throw std::runtime_error("MARCH: unit " + std::to_string(command.unitId) + " not found");
            }

            const core::Position target = toPosition(command.targetX, command.targetY);
            if (!world.getGrid().isInBounds(target)) {
                throw std::runtime_error("MARCH: target is out of map bounds");
            }

            auto& components = unit->getComponents();
            if (!components.has<Movement>()) {
                return;  // static units stay where they are
            }

            const core::Position position = unit->getPosition();
            events.publish(io::MarchStarted{
                .unitId = command.unitId,
                .x = static_cast<uint32_t>(position.x),
                .y = static_cast<uint32_t>(position.y),
                .targetX = command.targetX,
                .targetY = command.targetY,
            });

            if (position == target) {
                components.remove<MarchTarget>();
                events.publish(io::MarchEnded{.unitId = command.unitId, .x = command.targetX, .y = command.targetY});
                
                return;
            }

            components.add<MarchTarget>(target);
        }
    }

    void registerMarch(io::CommandParser& parser, core::World& world, core::EventBus& events) {
        parser.add<io::March>([&world, &events](io::March command) {
            startMarch(world, events, command);
        });
    }
}
