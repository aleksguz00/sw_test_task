#pragma once

namespace sw::core {
    class EventBus;
    class World;
}

namespace sw::io {
    class CommandParser;
}

namespace sw::features {

    // Regitsers SPAWN_HUNTER
    void registerHunter(io::CommandParser& parser, core::World& world, core::EventBus& events);
}
