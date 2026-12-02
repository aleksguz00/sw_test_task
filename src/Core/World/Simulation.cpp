#include "Core/World/Simulation.hpp"

#include "Core/Behavior/ActionContext.hpp"
#include "Core/Behavior/Behavior.hpp"
#include "Core/Events/CoreEvents.hpp"
#include "Core/Events/EventBus.hpp"
#include "Core/World/Entity.hpp"
#include "Core/World/World.hpp"

namespace sw::core {

    Simulation::Simulation(World& world, EventBus& events, Random& random)
        : m_World(world), m_Events(events), m_Random(random) {}

    void Simulation::run() {
        removeMarkedEntities();

        while (m_World.getEntityCount() > 1) {
            m_Tick++;

            const bool anyoneActed = runTick();
            removeMarkedEntities();

            if (!anyoneActed) {
                break;
            }
        }
	}

	bool Simulation::runTick() {
        bool anyoneActed = false;

        for (EntityId id : m_World.getEntityIds()) {
            Entity* entity = m_World.findEntity(id);

            if (!entity) {
                continue;
            }

            Behavior* behavior = entity->getComponents().get<Behavior>();

            if (!behavior) {
                continue;
            }

            ActionContext context{m_World, m_Events, m_Random, *entity};

            if (behavior->act(context)) {
                anyoneActed = true;
            }
        }

        return anyoneActed;
	}

	void Simulation::removeMarkedEntities() {
        for (EntityId id : m_World.removeMarkedEntities()) {
            m_Events.publish(EntityRemoved{.id = id});
        }
    }
}

