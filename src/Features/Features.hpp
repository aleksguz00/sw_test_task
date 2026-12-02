#pragma once

namespace sw::core {
    class EventBus;
    class World;
}

namespace sw::io {
    class CommandParser;
}

namespace sw::features {

    // Registers the commands of every feature. A new unit = one more line in Features.cpp.
    void registerFeatures(io::CommandParser& parser, core::World& world, core::EventBus& events);
}
