#include "Features/Common/Actions/MoveToMarchTarget.hpp"

#include <algorithm>
#include <cstdint>
#include <vector>

#include "Core/Behavior/ActionContext.hpp"
#include "Core/Events/EventBus.hpp"
#include "Core/World/World.hpp"
#include "Features/Common/Components/MarchTarget.hpp"
#include "Features/Common/Components/Movement.hpp"

#include <IO/Events/MarchEnded.hpp>
#include <IO/Events/UnitMoved.hpp>


namespace sw::features {

    namespace {

        int32_t sign(int32_t value) {
            return (value > 0) - (value < 0);
        }

        // Adjacent cells strictly closer to target, the direct step first, then by distance.
        std::vector<core::Position> getStepCandidates(core::Position from, core::Position target) {
            const core::Position direct{from.x + sign(target.x - from.x), from.y + sign(target.y - from.y)};
            const uint32_t currentDistance = core::distance(from, target);

            std::vector<core::Position> candidates{direct};

            for (int32_t dx = -1; dx <= 1; ++dx) {
                for (int32_t dy = -1; dy <= 1; ++dy) {
                    const core::Position cell{from.x + dx, from.y + dy};

                    if (cell != from && cell != direct && core::distance(cell, target) < currentDistance) {
                        candidates.push_back(cell);
                    }
                }
            }

            std::stable_sort(candidates.begin() + 1, candidates.end(), [target](core::Position a, core::Position b) {
                return core::distance(a, target) < core::distance(b, target);
            });

            return candidates;
        }

        bool tryStep(core::World& world, core::Entity& entity, core::Position target) {
            for (core::Position cell : getStepCandidates(entity.getPosition(), target)) {
                if (world.moveEntity(entity, cell)) {
                    return true;
                }
            }

            return false;
        }
    }

    bool MoveToMarchTarget::tryExecute(core::ActionContext& context) {
        core::Entity& self = context.self;
        auto& components = self.getComponents();

        const auto* march = components.get<MarchTarget>();
        const auto* movement = components.get<Movement>();

        if (!march || !movement) {
            return false;
        }

        const core::Position target = march->target;
        bool moved = false;

        for (uint32_t step = 0; step < movement->speed && self.getPosition() != target; ++step) {
            if (!tryStep(context.world, self, target)) {
                break;
            }
            
            moved = true;

            const core::Position position = self.getPosition();
            context.events.publish(io::UnitMoved{
                .unitId = self.getId(),
                .x = static_cast<uint32_t>(position.x),
                .y = static_cast<uint32_t>(position.y),
            });
        }

        if (self.getPosition() == target) {
            components.remove<MarchTarget>();
            context.events.publish(io::MarchEnded{
                .unitId = self.getId(),
                .x = static_cast<uint32_t>(target.x),
                .y = static_cast<uint32_t>(target.y),
            });
        }

        return moved;
    }
}
