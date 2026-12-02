#pragma once

namespace sw::core {
    class EventBus;
    class World;
}

namespace sw::io {
    class CommandParser;
}

namespace sw::features {

    // Registers MARCH, gives a unit a MarchTarget. Units without Movement ignore the order
    void registerMarch(io::CommandParser& parser, core::World& world, core::EventBus& events);
}
