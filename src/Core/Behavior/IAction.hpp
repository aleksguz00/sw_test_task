#pragma once

namespace sw::core {

    struct ActionContext;

    // Contract: tryExecute either does nothing and returns false (the action is not
    // applicable right now and we can try another action, f.e couldn't attack -> move), or performs the action and returns true (the turn is spent).
    // All checks must happen before any change to the world.
    class IAction {

    public:
        
        virtual ~IAction() = default;

        virtual bool tryExecute(ActionContext& context) = 0;
    };
}
