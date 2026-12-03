#ifndef SPURV_INPUTBINDING_H
#define SPURV_INPUTBINDING_H

#include <entt/entt.hpp>
#include <vector>


namespace Spurv::Input
{

enum class EButtonTrigger
{
      Pressed
    , Released
    , PressedAndReleased
    , Held
};

template <typename ValueType>
struct InputBinding
{
    struct KeyListener
    {
        int Key;
        ValueType Value;
    };

    std::vector<KeyListener> Keys;
    EButtonTrigger eTrigger = EButtonTrigger::Pressed;
    entt::delegate<void(ValueType, const std::vector<int>&)> Function;
    entt::delegate<bool()> Condition;
};

}

#endif //SPURV_INPUTBINDING_H
