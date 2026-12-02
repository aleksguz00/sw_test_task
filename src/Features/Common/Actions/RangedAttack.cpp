#include "Features/Common/Actions/RangedAttack.hpp"

#include "Core/Behavior/ActionContext.hpp"
#include "Core/Utils/Random.hpp"
#include "Core/World/Entity.hpp"
#include "Core/World/World.hpp"
#include "Features/Common/Combat/Damage.hpp"


namespace sw::features {

    bool RangedAttack::isBlockedByNeighbours(core::ActionContext& context) const {
        if (m_NeighbourRule == NeighbourRule::Ignored) {
            return false;
        }

        const core::Entity& self = context.self;
        const auto isOther = [&self](const core::Entity& other) {
            return other.getId() != self.getId();
        };

        return !context.world.findEntitiesInRange(
            self.getPosition(),
            1,
            1,
            isOther
        ).empty();
    }

    bool RangedAttack::tryExecute(core::ActionContext& context) {
        const core::Entity& self = context.self;

        if (isBlockedByNeighbours(context)) {
            return false;
        }

        auto targets = context.world.findEntitiesInRange(
            self.getPosition(),
            m_MinRange,
            m_MaxRange,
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

