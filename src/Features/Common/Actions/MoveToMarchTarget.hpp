#pragma once

#include "Core/Behavior/IAction.hpp"

namespace sw::features {

    class MoveToMarchTarget : public core::IAction {

    public:

        bool tryExecute(core::ActionContext& context) override;
    };
}
