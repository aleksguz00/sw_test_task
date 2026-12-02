#pragma once

namespace sw::core {
    
    class World;
    class EventBus;
    class Random;
    class Entity;

    struct ActionContext {
        World& world;         // find targets, make a move
        EventBus& events;     // create an event
        Random& random;       // pick a rand target
        Entity& self;         // unit itself
    };
}
