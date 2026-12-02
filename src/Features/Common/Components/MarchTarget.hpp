#pragma once

#include "Core/Components/Components.hpp"
#include "Core/Math/Position.hpp"


namespace sw::features {

    // This component will be deleted, once target is reached
    struct MarchTarget : core::IComponent {

        explicit MarchTarget(core::Position target) : target(target) {}

        core::Position target;
    };
}
