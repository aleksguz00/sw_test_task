#include "Features/Common/Actions/MeleeAttack.hpp"

#include "Core/Behavior/ActionContext.hpp"
#include "Core/Utils/Random.hpp"
#include "Core/World/Entity.hpp"
#include "Core/World/World.hpp"
#include "Features/Common/Combat/Damage.hpp"

namespace sw::features {

	bool MeleeAttack::tryExecute(core::ActionContext& context) {
        const core::Entity& self = context.self;

        auto targets = context.world.findEntitiesInRange(
            self.getPosition(), 1, 1,
            [&self](const core::Entity& other) {
                return canAttack(self, other);
            }
        );

        if (targets.empty()) {
            return false;
        }

        dealDamage(context, *context.random.pick(targets), m_Damage);

        return true;
	}
}
