#pragma once

#include <cstdint>

#include "Core/Behavior/IAction.hpp"


namespace sw::features {
    
    class MeleeAttack : public core::IAction {

    public:

        explicit MeleeAttack(uint32_t damage) : m_Damage(damage) {}

        bool tryExecute(core::ActionContext& context) override;

    private:

        uint32_t m_Damage;
    };
}
