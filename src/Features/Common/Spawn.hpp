#pragma once

#include <cstdint>
#include <memory>
#include <string>

#include "Core/Math/Position.hpp"

namespace sw::core {
    class Entity;
    class EventBus;
    class World;
}

namespace sw::features {

    [[nodiscard]] inline core::Position toPosition(uint32_t x, uint32_t y) {
        return core::Position{static_cast<int32_t>(x), static_cast<int32_t>(y)};
    }

    core::Entity& spawnUnit(core::World& world, core::EventBus& events, std::unique_ptr<core::Entity> unit, const std::string& unitType);
}
