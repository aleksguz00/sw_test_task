#pragma once

#include <cstdint>

namespace sw::core {

    class World;
    class EventBus;
    class Random;

    // Tick 1 is the setup tick
    // Units start acting from tick 2
    class Simulation {

    public:
        
        Simulation(World& world, EventBus& events, Random& random);

        [[nodiscard]] uint64_t getCurrentTick() const { return m_Tick; }

        void run();

    private:

        bool runTick();

        void removeMarkedEntities();

        World& m_World;
        EventBus& m_Events;
        Random& m_Random;

        uint64_t m_Tick = 1;
    };
}
