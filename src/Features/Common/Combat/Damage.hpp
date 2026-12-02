#pragma once

#include <cstdint>


namespace sw::core {
    struct ActionContext;
    class Entity;
}

namespace sw::features {

    [[nodiscard]] bool canAttack(const core::Entity& self, const core::Entity& other);

    void dealDamage(core::ActionContext& context, core::Entity& target, uint32_t damage);
}
