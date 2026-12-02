#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdlib>

namespace sw::core {

    struct Position {
        int32_t x{};
        int32_t y{};

        bool operator==(const Position&) const = default;
    };

    inline uint32_t distance(Position a, Position b) {
        return static_cast<uint32_t>(std::max(std::abs(a.x - b.x), std::abs(a.y - b.y)));
    }
}
