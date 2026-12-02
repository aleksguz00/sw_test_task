#pragma once

#include <concepts>
#include <memory>
#include <utility>
#include <vector>

#include "Core/Behavior/ActionContext.hpp"
#include "Core/Behavior/IAction.hpp"
#include "Core/Components/Components.hpp"

namespace sw::core {

    class Behavior : public IComponent {

    public:

        template<std::derived_from<IAction> TAction, class... Args>
        Behavior& add(Args&&... args) {
            m_Actions.push_back(std::make_unique<TAction>(std::forward<Args>(args)...));

            return *this;
        }

        bool act(ActionContext& context) {
            for (const auto& action : m_Actions) {
                if (action->tryExecute(context)) {
                    return true;
                }
            }

            return false;
        }

    private:
        
        std::vector<std::unique_ptr<IAction>> m_Actions;
    };
}
