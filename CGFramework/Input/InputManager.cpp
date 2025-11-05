#include "../pch.h"
#include "InputManager.h"
#include <GL/freeglut.h>

namespace CG {

    InputManager::InputManager()
        : m_MousePosition(0.0f)
        , m_PreviousMousePosition(0.0f)
        , m_MouseDelta(0.0f)
        , m_MouseScroll(0.0f)
        , m_FirstMouseMove(true)
    {
        m_CurrentKeys.reset();
        m_PreviousKeys.reset();
        m_CurrentMouseButtons.reset();
        m_PreviousMouseButtons.reset();
    }

    void InputManager::Update() {
        // 이전 프레임 상태 저장
        m_PreviousKeys = m_CurrentKeys;
        m_PreviousMouseButtons = m_CurrentMouseButtons;
        m_PreviousMousePosition = m_MousePosition;

        // 마우스 델타 계산
        if (!m_FirstMouseMove) {
            m_MouseDelta = m_MousePosition - m_PreviousMousePosition;
        } else {
            m_MouseDelta = glm::vec2(0.0f);
        }

        // 스크롤은 프레임마다 리셋
        m_MouseScroll = 0.0f;
    }

    bool InputManager::IsKeyPressed(KeyCode key) const {
        int keyIndex = static_cast<int>(key);
        if (keyIndex >= 0 && keyIndex < MAX_KEYS) {
            return m_CurrentKeys[keyIndex];
        }
        return false;
    }

    bool InputManager::IsKeyJustPressed(KeyCode key) const {
        int keyIndex = static_cast<int>(key);
        if (keyIndex >= 0 && keyIndex < MAX_KEYS) {
            return m_CurrentKeys[keyIndex] && !m_PreviousKeys[keyIndex];
        }
        return false;
    }

    bool InputManager::IsKeyJustReleased(KeyCode key) const {
        int keyIndex = static_cast<int>(key);
        if (keyIndex >= 0 && keyIndex < MAX_KEYS) {
            return !m_CurrentKeys[keyIndex] && m_PreviousKeys[keyIndex];
        }
        return false;
    }

    bool InputManager::IsMouseButtonPressed(MouseButton button) const {
        int buttonIndex = static_cast<int>(button);
        if (buttonIndex >= 0 && buttonIndex < MAX_MOUSE_BUTTONS) {
            return m_CurrentMouseButtons[buttonIndex];
        }
        return false;
    }

    bool InputManager::IsMouseButtonJustPressed(MouseButton button) const {
        int buttonIndex = static_cast<int>(button);
        if (buttonIndex >= 0 && buttonIndex < MAX_MOUSE_BUTTONS) {
            return m_CurrentMouseButtons[buttonIndex] && !m_PreviousMouseButtons[buttonIndex];
        }
        return false;
    }

    bool InputManager::IsMouseButtonJustReleased(MouseButton button) const {
        int buttonIndex = static_cast<int>(button);
        if (buttonIndex >= 0 && buttonIndex < MAX_MOUSE_BUTTONS) {
            return !m_CurrentMouseButtons[buttonIndex] && m_PreviousMouseButtons[buttonIndex];
        }
        return false;
    }

    void InputManager::OnKeyDown(unsigned char key, int x, int y) {
        // 소문자로 정규화
        if (key >= 'A' && key <= 'Z') {
            key = key - 'A' + 'a';
        }
        m_CurrentKeys[key] = true;
    }

    void InputManager::OnKeyUp(unsigned char key, int x, int y) {
        // 소문자로 정규화
        if (key >= 'A' && key <= 'Z') {
            key = key - 'A' + 'a';
        }
        m_CurrentKeys[key] = false;
    }

    void InputManager::OnSpecialKeyDown(int key, int x, int y) {
        // GLUT 특수 키는 256 + key로 매핑
        int keyIndex = 256 + key;
        if (keyIndex < MAX_KEYS) {
            m_CurrentKeys[keyIndex] = true;
        }
    }

    void InputManager::OnSpecialKeyUp(int key, int x, int y) {
        // GLUT 특수 키는 256 + key로 매핑
        int keyIndex = 256 + key;
        if (keyIndex < MAX_KEYS) {
            m_CurrentKeys[keyIndex] = false;
        }
    }

    void InputManager::OnMouseButton(int button, int state, int x, int y) {
        if (button >= 0 && button < MAX_MOUSE_BUTTONS) {
            m_CurrentMouseButtons[button] = (state == GLUT_DOWN);
        }
    }

    void InputManager::OnMouseMove(int x, int y) {
        m_MousePosition = glm::vec2(static_cast<float>(x), static_cast<float>(y));

        if (m_FirstMouseMove) {
            m_PreviousMousePosition = m_MousePosition;
            m_FirstMouseMove = false;
        }
    }

    void InputManager::OnMouseWheel(int wheel, int direction, int x, int y) {
        m_MouseScroll = static_cast<float>(direction);
    }
}
