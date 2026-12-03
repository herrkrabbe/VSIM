#ifndef SPURV_INPUTMANAGER_H
#define SPURV_INPUTMANAGER_H

#include <array>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <deque>
#include <vector>
#include <Input/InputBinding.h>



namespace Spurv::Input
{



class InputManager
{
    struct ButtonEvent{ int Key; bool bDown;};

public:
    InputManager();

    void Initialize(GLFWwindow* window);

    void ProcessInput(float deltaTime);

    InputBinding<bool>& OnBool();
    InputBinding<float>& OnFloat();
    InputBinding<glm::vec2>& On2DVector();
    InputBinding<glm::vec3>& On3DVector();
    InputBinding<glm::vec2>& OnMouseMove();
    InputBinding<float>& OnMouseScroll();

    glm::vec2 GetMousePosition();
    void SetCursorCaptured(bool captured);

private:
    template<typename ValueType>
    ValueType SumHeldKeys(const InputBinding<ValueType>& binding, std::vector<int>& heldKeys) const;
    template<typename ValueType>
    void FirePressedOrReleased(std::deque<InputBinding<ValueType>>& bindings, const ButtonEvent& event);
    template<typename ValueType>
    void FireHeld(std::deque<InputBinding<ValueType>>& bindings, float deltaTime);



    static void OnKey(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void OnMouseButton(GLFWwindow* window, int button, int action, int mods);
    static void OnCursorPos(GLFWwindow* window, double xPos, double yPos);
    static void OnScroll(GLFWwindow* window, double xOffset, double yOffset);

    static bool IsInputAllowed(const entt::delegate<bool()>& condition);



public:
    bool bViewPortHovered = true;

private:
    GLFWwindow* mWindow = nullptr;

    std::vector<ButtonEvent> mButtonQueue;
    std::array<bool, GLFW_KEY_LAST+1> mKeysDown = {};

    double mLastMouseX = 0.0;
    double mLastMouseY = 0.0;
    glm::vec2 mMouseMoveSinceLastFrame = glm::vec2(0.0f);
    float mScrollSinceLastFrame = 0.0f;

    bool bCursorCaptured = false;

    std::deque<InputBinding<bool>> mBoolBindings;
    std::deque<InputBinding<float>> mFloatBindings;
    std::deque<InputBinding<glm::vec2>> m2DVectorBindings;
    std::deque<InputBinding<glm::vec3>> m3DVectorBindings;
    std::deque<InputBinding<glm::vec2>> mMouseMoveBindings;
    std::deque<InputBinding<float>> mMouseScrollBindings;

};



}


#endif //SPURV_INPUTMANAGER_H
