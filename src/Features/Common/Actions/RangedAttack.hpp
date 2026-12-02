#pragma once

#include <cstdint>

#include "Core/Behavior/IAction.hpp"


namespace sw::features {

    // Shoots one random attackable unit at distance [minRange, maxRange].
    class RangedAttack : public core::IAction {

    public:

        // Whether another unit in an adjacent cell prevents the shot (Hunter: yes, Tower: no).
        enum class NeighbourRule {
            BlocksShot,
            Ignored,
        };

        RangedAttack(uint32_t damage, uint32_t minRange, uint32_t maxRange, NeighbourRule neighbourRule)
            : m_Damage(damage), m_MinRange(minRange), m_MaxRange(maxRange), m_NeighbourRule(neighbourRule) {}

        bool tryExecute(core::ActionContext& context) override;

    private:

        [[nodiscard]] bool isBlockedByNeighbours(core::ActionContext& context) const;

        uint32_t m_Damage;
        uint32_t m_MinRange;
        uint32_t m_MaxRange;
        NeighbourRule m_NeighbourRule;
    };
}
