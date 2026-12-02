#include "Core/World/Grid.hpp"
#include "Core/World/Entity.hpp"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>

namespace sw::core {

	Grid::Grid(uint32_t width, uint32_t height)
        : m_Width(width), m_Height(height), m_Cells(size_t{width} * height) {}

    
    std::optional<EntityId> Grid::getOccupantAt(Position position) const {
        if (!isInBounds(position)) {
            return std::nullopt;
        }

        return m_Cells[getIndex(position)];
	}

	bool Grid::isInBounds(Position position) const {
		return position.x >= 0 && position.y >= 0
            && static_cast<uint32_t>(position.x) < m_Width
            && static_cast<uint32_t>(position.y) < m_Height;
	}

	bool Grid::isFree(Position position) const {
		return isInBounds(position) && !m_Cells[getIndex(position)].has_value();
	}

	void Grid::occupy(Position position, EntityId id) {
        if (!isFree(position)) {
            throw std::logic_error("Grid::occupy. Cell is out of bounds or occupied");
        }

        m_Cells[getIndex(position)] = id;
	}

	void Grid::release(Position position) {
        if (!isInBounds(position)) {
            throw std::logic_error("Grid::release. Cell is out of bounds");
        }

        m_Cells[getIndex(position)].reset();
	}

	size_t Grid::getIndex(Position position) const {
		return static_cast<size_t>(position.y) * m_Width + static_cast<size_t>(position.x);
	}
}
