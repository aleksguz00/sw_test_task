#include <exception>
#include <fstream>
#include <iostream>

#include "Core/Events/CoreEvents.hpp"
#include "Core/Events/EventBus.hpp"
#include "Core/Utils/Random.hpp"
#include "Core/World/Simulation.hpp"
#include "Core/World/World.hpp"
#include "Features/Features.hpp"

#include <IO/Commands/CreateMap.hpp>
#include <IO/Events/MapCreated.hpp>
#include <IO/Events/MarchEnded.hpp>
#include <IO/Events/MarchStarted.hpp>
#include <IO/Events/UnitAttacked.hpp>
#include <IO/Events/UnitDied.hpp>
#include <IO/Events/UnitMoved.hpp>
#include <IO/Events/UnitSpawned.hpp>
#include <IO/System/CommandParser.hpp>
#include <IO/System/EventLog.hpp>


namespace {

    using namespace sw;

    template <class TEvent>
    void logEvent(core::EventBus& events, EventLog& eventLog, const core::Simulation& simulation) {
        events.subscribe<TEvent>([&eventLog, &simulation](const TEvent& event) {
            eventLog.log(simulation.getCurrentTick(), TEvent{event});
        });
    }

    void setupEventLog(core::EventBus& events, EventLog& eventLog, const core::Simulation& simulation) {
        logEvent<io::MapCreated>(events, eventLog, simulation);
        logEvent<io::UnitSpawned>(events, eventLog, simulation);
        logEvent<io::MarchStarted>(events, eventLog, simulation);
        logEvent<io::MarchEnded>(events, eventLog, simulation);
        logEvent<io::UnitMoved>(events, eventLog, simulation);
        logEvent<io::UnitAttacked>(events, eventLog, simulation);

        events.subscribe<core::EntityRemoved>([&eventLog, &simulation](const core::EntityRemoved& event) {
            eventLog.log(simulation.getCurrentTick(), io::UnitDied{.unitId = event.id});
        });
    }

    void registerCommands(io::CommandParser& parser, core::World& world, core::EventBus& events) {
        parser.add<io::CreateMap>([&world, &events](io::CreateMap command) {
            world.createMap(command.width, command.height);
            events.publish(io::MapCreated{.width = command.width, .height = command.height});
        });

        features::registerFeatures(parser, world, events);
    }

    void runScenario(std::istream& scenario) {
        core::World world;
        core::EventBus events;
        core::Random random;
        core::Simulation simulation(world, events, random);
        EventLog eventLog;

        setupEventLog(events, eventLog, simulation);

        io::CommandParser parser;
        registerCommands(parser, world, events);

        parser.parse(scenario);
        simulation.run();
    }
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <scenario file>\n";

        return 1;
    }

    std::ifstream file(argv[1]);

    if (!file) {
        std::cerr << "Error: file not found - " << argv[1] << '\n';

        return 1;
    }

    try {
        runScenario(file);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        
        return 1;
    }

    return 0;
}
