#include <Input/InputManager.h>
#include <Core/Log.h>


Spurv::Input::InputManager::InputManager()
{
}

void Spurv::Input::InputManager::Initialize(GLFWwindow *window)
{
    mWindow = window;
    glfwSetWindowUserPointer(mWindow, this);
    glfwGetCursorPos(mWindow, &mLastMouseX, &mLastMouseY);


    glfwSetKeyCallback(mWindow, OnKey);
    glfwSetMouseButtonCallback(mWindow, OnMouseButton);
    glfwSetCursorPosCallback(mWindow, OnCursorPos);
    glfwSetScrollCallback(mWindow, OnScroll);
}


void Spurv::Input::InputManager::ProcessInput(float deltaTime)
{
    for (const ButtonEvent& event : mButtonQueue)
    {
        if (event.bDown and (not bViewPortHovered and not bCursorCaptured))
            continue;
        if (not event.bDown and not mKeysDown[event.Key])
            continue;

        mKeysDown[event.Key] = event.bDown;
        FirePressedOrReleased(mBoolBindings, event);
        FirePressedOrReleased(mFloatBindings, event);
        FirePressedOrReleased(m2DVectorBindings, event);
        FirePressedOrReleased(m3DVectorBindings, event);
    }
    mButtonQueue.clear();

    if (bViewPortHovered or bCursorCaptured)
    {
        if (mMouseMoveSinceLastFrame != glm::vec2(0.0f, 0.0f))
        {
            for (InputBinding<glm::vec2>& mouseMoveBinding : mMouseMoveBindings)
            {
                if (not mouseMoveBinding.Function)
                    continue;

                if (not IsInputAllowed(mouseMoveBinding.Condition))
                    continue;

                mouseMoveBinding.Function(mMouseMoveSinceLastFrame, {});
            }
        }
        if (mScrollSinceLastFrame != 0.0f)
        {
            for (InputBinding<float>& mouseScrollBinding : mMouseScrollBindings)
            {
                if (not mouseScrollBinding.Function)
                    continue;

                if (not IsInputAllowed(mouseScrollBinding.Condition))
                    continue;

                mouseScrollBinding.Function(mScrollSinceLastFrame, {});
            }
        }
    }
    mMouseMoveSinceLastFrame = glm::vec2(0.0f);
    mScrollSinceLastFrame = 0.0f;

    FireHeld(mBoolBindings, deltaTime);
    FireHeld(mFloatBindings, deltaTime);
    FireHeld(m2DVectorBindings, deltaTime);
    FireHeld(m3DVectorBindings, deltaTime);
}


Spurv::Input::InputBinding<bool> & Spurv::Input::InputManager::OnBool()
{
    return mBoolBindings.emplace_back();
}


Spurv::Input::InputBinding<float> & Spurv::Input::InputManager::OnFloat()
{
    return mFloatBindings.emplace_back();
}


Spurv::Input::InputBinding<glm::vec<2, float>> & Spurv::Input::InputManager::On2DVector()
{
    return m2DVectorBindings.emplace_back();
}


Spurv::Input::InputBinding<glm::vec<3, float>> & Spurv::Input::InputManager::On3DVector()
{
    return m3DVectorBindings.emplace_back();
}


Spurv::Input::InputBinding<glm::vec<2, float>> & Spurv::Input::InputManager::OnMouseMove()
{
    return mMouseMoveBindings.emplace_back();
}


Spurv::Input::InputBinding<float> & Spurv::Input::InputManager::OnMouseScroll()
{
    return mMouseScrollBindings.emplace_back();
}


glm::vec2 Spurv::Input::InputManager::GetMousePosition()
{
    return {mLastMouseX, mLastMouseY};
}


void Spurv::Input::InputManager::SetCursorCaptured(bool captured)
{
    if (captured)
    {
        glfwSetInputMode(mWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        if (glfwRawMouseMotionSupported())
            glfwSetInputMode(mWindow, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
    }
    else
    {
        glfwSetInputMode(mWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        if (glfwRawMouseMotionSupported())
            glfwSetInputMode(mWindow, GLFW_RAW_MOUSE_MOTION, GLFW_FALSE);
    }

    bCursorCaptured = captured;
    glfwGetCursorPos(mWindow, &mLastMouseX, &mLastMouseY);
}



template<typename ValueType>
ValueType Spurv::Input::InputManager::SumHeldKeys(const InputBinding<ValueType> &binding,
    std::vector<int> &heldKeys) const
{
    ValueType total = ValueType(0);
    for (size_t k = 0; k < binding.Keys.size(); k++)
    {
        if (mKeysDown[binding.Keys[k].Key])
        {
            total += binding.Keys[k].Value;
            heldKeys.push_back(binding.Keys[k].Key);
        }
    }

    return total;
}


template<typename ValueType>
void Spurv::Input::InputManager::FirePressedOrReleased(std::deque<InputBinding<ValueType>> &bindings,
    const ButtonEvent &event)
{
    EButtonTrigger trigger;
    if (event.bDown)
        trigger = EButtonTrigger::Pressed;
    else
        trigger = EButtonTrigger::Released;


    for (InputBinding<ValueType>& binding : bindings)
    {
        if (binding.eTrigger != trigger and binding.eTrigger != EButtonTrigger::PressedAndReleased)
            continue;

        if (not binding.Function)
            continue;

        if (not IsInputAllowed(binding.Condition))
            continue;

        bool bAnyBindingKeysAreValid = false;
        for (size_t k = 0; k < binding.Keys.size(); k++)
        {
            if (binding.Keys[k].Key == event.Key)
                bAnyBindingKeysAreValid = true;
        }
        if (not bAnyBindingKeysAreValid)
            continue;

        std::vector<int> heldKeys;
        ValueType total = SumHeldKeys(binding, heldKeys);
        binding.Function(total, {event.Key});
    }
}


template<typename ValueType>
void Spurv::Input::InputManager::FireHeld(std::deque<InputBinding<ValueType>> &bindings, float deltaTime)
{
    for (InputBinding<ValueType>& binding : bindings)
    {
        if (binding.eTrigger != EButtonTrigger::Held)
            continue;

        if (not binding.Function)
            continue;

        if (not IsInputAllowed(binding.Condition))
            continue;


        std::vector<int> heldKeys;
        ValueType total = SumHeldKeys(binding, heldKeys);
        if (heldKeys.empty())
            continue;
        binding.Function(total * deltaTime, heldKeys);
    }
}







void Spurv::Input::InputManager::OnKey(GLFWwindow *window, int key, int scancode, int action, int mods)
{
    auto* inputManager = static_cast<InputManager*>(glfwGetWindowUserPointer(window));
    if (not inputManager)
        return;

    if (key == GLFW_KEY_UNKNOWN or action == GLFW_REPEAT)
        return;

    if (action == GLFW_PRESS)
        inputManager->mButtonQueue.push_back({key, true});
    else
        inputManager->mButtonQueue.push_back({key, false});
}


void Spurv::Input::InputManager::OnMouseButton(GLFWwindow *window, int button, int action, int mods)
{
    auto* inputManager = static_cast<InputManager*>(glfwGetWindowUserPointer(window));
    if (not inputManager)
        return;

    if (action == GLFW_PRESS)
        inputManager->mButtonQueue.push_back({button, true});
    else
        inputManager->mButtonQueue.push_back({button, false});
}


void Spurv::Input::InputManager::OnCursorPos(GLFWwindow *window, double xPos, double yPos)
{
    auto* inputManager = static_cast<InputManager*>(glfwGetWindowUserPointer(window));
    if (not inputManager)
        return;

    inputManager->mMouseMoveSinceLastFrame += glm::vec2(xPos - inputManager->mLastMouseX, yPos - inputManager->mLastMouseY);
    inputManager->mLastMouseX = xPos;
    inputManager->mLastMouseY = yPos;
}


void Spurv::Input::InputManager::OnScroll(GLFWwindow *window, double xOffset, double yOffset)
{
    auto* inputManager = static_cast<InputManager*>(glfwGetWindowUserPointer(window));
    if (not inputManager)
        return;

    inputManager->mScrollSinceLastFrame += static_cast<float>(yOffset);
}


bool Spurv::Input::InputManager::IsInputAllowed(const entt::delegate<bool()> &condition)
{
    if (not condition)
        return true;

    return condition();
}