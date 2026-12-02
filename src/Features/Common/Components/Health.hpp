#pragma once

#include <cstdint>

#include "Core/Components/Components.hpp"


namespace sw::features {

    // If this component is missing then such Unit can't be attacked
    struct Health : core::IComponent {

        explicit Health(uint32_t hp) : hp(hp) {}

        uint32_t hp;
    };
}
