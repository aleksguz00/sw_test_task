#pragma once

#include <memory>
#include <typeindex>
#include <unordered_map>
#include <concepts>

namespace sw::core {

    struct IComponent {
        virtual ~IComponent() = default;
    };

    class Components {

    public:

        template<std::derived_from<IComponent> T, class... Args>
        T& add(Args&&... args) {
            auto component = std::make_unique<T>(std::forward<Args>(args)...);
            T& ref = *component;
            m_Items.insert_or_assign(typeid(T), std::move(component));

            return ref;
        }

        // non-const comp obj
        template<std::derived_from<IComponent> T>
        T* get() {
            auto it = m_Items.find(typeid(T));

            return it != m_Items.end() ? static_cast<T*>(it->second.get()) : nullptr;
        }

        // for const objects to prevent change value through ptr
        template <std::derived_from<IComponent> T>
        const T* get() const {
            auto it = m_Items.find(typeid(T));

            return it != m_Items.end() ? static_cast<const T*>(it->second.get()) : nullptr;
        }

        template <std::derived_from<IComponent> T>
        bool has() const {
            return m_Items.contains(typeid(T));
        }

        template <std::derived_from<IComponent> T>
        void remove() {
            m_Items.erase(typeid(T));
        }

    private:
        std::unordered_map<std::type_index, std::unique_ptr<IComponent>> m_Items;
    };
}
