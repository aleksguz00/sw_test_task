#pragma once

#include "Core/World/Entity.hpp"

namespace sw::core {

    struct EntityRemoved {
        EntityId id{};
    };
}
