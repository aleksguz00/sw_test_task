#pragma once

#include <functional>
#include <typeindex>
#include <unordered_map>
#include <vector>

namespace sw::core {

    class EventBus {

    public:

        template<class TEvent>
        using Handler = std::function<void(const TEvent&)>;

        // Subscribe before the simulation starts. Subscribing from inside a handler is not supported
        template<class TEvent>
        void subscribe(Handler<TEvent> handler) {
            m_Handlers[typeid(TEvent)].push_back(
                [handler = std::move(handler)](const void* event) {
                    handler(*static_cast<const TEvent*>(event));
                }
            );
        }

        template<class TEvent>
        void publish(const TEvent& event) const {
            auto it = m_Handlers.find(typeid(TEvent));

            if (it == m_Handlers.end()) {
                return;
            }

            for (const auto& handler : it->second) {
                handler(&event);
            }
        }

    private:

        using ErasedHandler = std::function<void(const void*)>;

        std::unordered_map<std::type_index, std::vector<ErasedHandler>> m_Handlers;
    };
}
