#pragma once

#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <vector>

namespace sw::core {

    class Random {

    public:
        
        Random() : m_Engine(std::random_device{}()) {}
        explicit Random(uint32_t seed) : m_Engine(seed) {}

        [[nodiscard]] size_t getIndex(size_t size) {
            if (size == 0) {
                throw std::logic_error("Random::getIndex. Empty range");
            }

            std::uniform_int_distribution<size_t> distribution(0, size - 1);

            return distribution(m_Engine);
        }

        template<class T>
        [[nodiscard]] const T& pick(const std::vector<T>& items) {
            return items[getIndex(items.size())];
        }

    private:
        
        std::mt19937 m_Engine;
    };
}
