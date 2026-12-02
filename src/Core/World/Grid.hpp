#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

#include "Core/Math/Position.hpp"
#include "Core/World/Entity.hpp"

namespace sw::core {

    class Grid {

    public:

        Grid(uint32_t width, uint32_t height);

        [[nodiscard]] uint32_t getWidth() const { return m_Width; }
        [[nodiscard]] uint32_t getHeight() const { return m_Height; }

        [[nodiscard]] std::optional<EntityId> getOccupantAt(Position position) const;
        [[nodiscard]] bool isInBounds(Position position) const;
        [[nodiscard]] bool isFree(Position position) const;

        void occupy(Position position, EntityId id);
        void release(Position position);

    private:

        [[nodiscard]] size_t getIndex(Position position) const;

        uint32_t m_Width;
        uint32_t m_Height;
        std::vector<std::optional<EntityId>> m_Cells;
    };
}
