#include "Features/Common/Combat/Damage.hpp"

#include <stdexcept>

#include "Core/Behavior/ActionContext.hpp"
#include "Core/Events/EventBus.hpp"
#include "Core/World/Entity.hpp"
#include "Features/Common/Components/Health.hpp"

#include <IO/Events/UnitAttacked.hpp>


namespace sw::features {

    bool canAttack(const core::Entity& self, const core::Entity& other) {
        return other.getId() != self.getId() && other.getComponents().has<Health>();
	}

	void dealDamage(core::ActionContext& context, core::Entity& target, uint32_t damage) {
        auto* health = target.getComponents().get<Health>();

        if (!health) {
            throw std::logic_error("dealDamage. Target has np Health component");
        }

        // overflow protection. HP is uint
        health->hp = damage >= health->hp ? 0 : health->hp - damage;

        context.events.publish(io::UnitAttacked{
            .attackerUnitId = context.self.getId(),
            .targetUnitId = target.getId(),
            .damage = damage,
            .targetHp = health->hp
        });

        if (health->hp == 0) {
            target.markForRemoval();
        }
    }
}
