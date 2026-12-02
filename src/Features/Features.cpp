#include "Features/Features.hpp"

#include "Features/Hunter/Hunter.hpp"
#include "Features/March/March.hpp"
#include "Features/Swordsman/Swordsman.hpp"

namespace sw::features {

    void registerFeatures(io::CommandParser& parser, core::World& world, core::EventBus& events) {
        registerSwordsman(parser, world, events);
        registerHunter(parser, world, events);
        registerMarch(parser, world, events);
    }
}
