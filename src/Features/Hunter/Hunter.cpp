#include "Features/Hunter/Hunter.hpp"

#include <memory>

#include "Core/Behavior/Behavior.hpp"
#include "Core/Components/BlocksCell.hpp"
#include "Core/World/Entity.hpp"
#include "Core/World/World.hpp"
#include "Features/Common/Actions/MeleeAttack.hpp"
#include "Features/Common/Actions/MoveToMarchTarget.hpp"
#include "Features/Common/Actions/RangedAttack.hpp"
#include "Features/Common/Components/Health.hpp"
#include "Features/Common/Components/Movement.hpp"
#include "Features/Common/Spawn.hpp"

#include <IO/Commands/SpawnHunter.hpp>
#include <IO/System/CommandParser.hpp>

namespace sw::features {

    namespace {

        constexpr uint32_t RangedMinDistance = 2;

        std::unique_ptr<core::Entity> createHunter(const io::SpawnHunter& command) {
            auto unit = std::make_unique<core::Entity>(command.unitId, toPosition(command.x, command.y));
            auto& components = unit->getComponents();

            components.add<core::BlocksCell>();
            components.add<Health>(command.hp);
            components.add<Movement>(1);
            components.add<core::Behavior>()
                .add<RangedAttack>(command.agility, RangedMinDistance, command.range, RangedAttack::NeighbourRule::BlocksShot)
                .add<MeleeAttack>(command.strength)
                .add<MoveToMarchTarget>();

            return unit;
        }
    }

    void registerHunter(io::CommandParser& parser, core::World& world, core::EventBus& events) {
        parser.add<io::SpawnHunter>([&world, &events](io::SpawnHunter command) {
            spawnUnit(world, events, createHunter(command), "Hunter");
        });
    }
}
