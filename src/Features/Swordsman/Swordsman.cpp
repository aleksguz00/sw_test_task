#include "Features/Swordsman/Swordsman.hpp"

#include <memory>

#include "Core/Behavior/Behavior.hpp"
#include "Core/Components/BlocksCell.hpp"
#include "Core/World/Entity.hpp"
#include "Core/World/World.hpp"
#include "Features/Common/Actions/MeleeAttack.hpp"
#include "Features/Common/Actions/MoveToMarchTarget.hpp"
#include "Features/Common/Components/Health.hpp"
#include "Features/Common/Components/Movement.hpp"
#include "Features/Common/Spawn.hpp"

#include <IO/Commands/SpawnSwordsman.hpp>
#include <IO/System/CommandParser.hpp>

namespace sw::features {

    namespace {

        std::unique_ptr<core::Entity> createSwordsman(const io::SpawnSwordsman& command) {
            auto unit = std::make_unique<core::Entity>(command.unitId, toPosition(command.x, command.y));
            auto& components = unit->getComponents();

            components.add<core::BlocksCell>();
            components.add<Health>(command.hp);
            components.add<Movement>(1);
            components.add<core::Behavior>()
                .add<MeleeAttack>(command.strength)
                .add<MoveToMarchTarget>();

            return unit;
        }
    }

    void registerSwordsman(io::CommandParser& parser, core::World& world, core::EventBus& events) {
        parser.add<io::SpawnSwordsman>([&world, &events](io::SpawnSwordsman command) {
            spawnUnit(world, events, createSwordsman(command), "Swordsman");
        });
    }
}
