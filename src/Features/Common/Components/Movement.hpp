#pragma once

#include <cstdint>

#include "Core/Components/Components.hpp"



namespace sw::features {

    // Those units that don't have this component skip MARCH
    struct Movement : core::IComponent {
        
        explicit Movement(uint32_t speed) : speed(speed) {}

        uint32_t speed; // cells per turn
    };
}
