#pragma once

namespace sw::core {
    class EventBus;
    class World;
}

namespace sw::io {
    class CommandParser;
}

namespace sw::features {

    // Registers SPAWN_SWORDSMAN
    void registerSwordsman(io::CommandParser& parser, core::World& world, core::EventBus& events);
}
