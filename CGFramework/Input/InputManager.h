#pragma once
#include "../CGFrameworkAPI.h"
#include <glm/glm.hpp>
#include <array>
#include <bitset>

namespace CG {

    /**
     * @brief 키코드 열거형
     */
    enum class KeyCode {
        // 알파벳
        A = 'a', B = 'b', C = 'c', D = 'd', E = 'e', F = 'f', G = 'g', H = 'h',
        I = 'i', J = 'j', K = 'k', L = 'l', M = 'm', N = 'n', O = 'o', P = 'p',
        Q = 'q', R = 'r', S = 's', T = 't', U = 'u', V = 'v', W = 'w', X = 'x',
        Y = 'y', Z = 'z',

        // 숫자
        Num0 = '0', Num1 = '1', Num2 = '2', Num3 = '3', Num4 = '4',
        Num5 = '5', Num6 = '6', Num7 = '7', Num8 = '8', Num9 = '9',

        // 특수키 (GLUT 상수)
        Escape = 27,
        Space = ' ',
        Enter = 13,
        Tab = 9,
        Backspace = 8,

        // 방향키 (GLUT_KEY_* + 256 offset)
        Left = 256 + 100,
        Up = 256 + 101,
        Right = 256 + 102,
        Down = 256 + 103,

        // 기능키
        F1 = 256 + 1, F2 = 256 + 2, F3 = 256 + 3, F4 = 256 + 4,
        F5 = 256 + 5, F6 = 256 + 6, F7 = 256 + 7, F8 = 256 + 8,
        F9 = 256 + 9, F10 = 256 + 10, F11 = 256 + 11, F12 = 256 + 12,

        // 수정자 키
        LeftShift = 256 + 112,
        RightShift = 256 + 113,
        LeftCtrl = 256 + 114,
        RightCtrl = 256 + 115,
        LeftAlt = 256 + 116,
        RightAlt = 256 + 117
    };

    /**
     * @brief 마우스 버튼 열거형
     */
    enum class MouseButton {
        Left = 0,
        Middle = 1,
        Right = 2,
        Button4 = 3,
        Button5 = 4
    };

    /**
     * @brief 입력 관리 클래스 (Singleton)
     *
     * 키보드와 마우스 입력을 관리합니다.
     * 실무에서는 입력 시스템을 통해 모든 입력을 중앙화하여 관리합니다.
     */
    class CG_API InputManager {
    public:
        static InputManager& GetInstance() {
            static InputManager instance;
            return instance;
        }

        /**
         * @brief 프레임 업데이트 (이전 프레임 상태 저장)
         */
        void Update();

        // === 키보드 입력 ===

        /**
         * @brief 키가 현재 눌려있는지 확인
         */
        bool IsKeyPressed(KeyCode key) const;

        /**
         * @brief 키가 이번 프레임에 눌렸는지 확인 (한 번만 true)
         */
        bool IsKeyJustPressed(KeyCode key) const;

        /**
         * @brief 키가 이번 프레임에 떼어졌는지 확인
         */
        bool IsKeyJustReleased(KeyCode key) const;

        // === 마우스 입력 ===

        /**
         * @brief 마우스 버튼이 눌려있는지 확인
         */
        bool IsMouseButtonPressed(MouseButton button) const;

        /**
         * @brief 마우스 버튼이 이번 프레임에 눌렸는지 확인
         */
        bool IsMouseButtonJustPressed(MouseButton button) const;

        /**
         * @brief 마우스 버튼이 이번 프레임에 떼어졌는지 확인
         */
        bool IsMouseButtonJustReleased(MouseButton button) const;

        /**
         * @brief 마우스 위치 반환
         */
        inline glm::vec2 GetMousePosition() const { return m_MousePosition; }

        /**
         * @brief 마우스 이동량 (델타) 반환
         */
        inline glm::vec2 GetMouseDelta() const { return m_MouseDelta; }

        /**
         * @brief 마우스 스크롤 값 반환
         */
        inline float GetMouseScroll() const { return m_MouseScroll; }

        // === GLUT 콜백 함수들 ===
        void OnKeyDown(unsigned char key, int x, int y);
        void OnKeyUp(unsigned char key, int x, int y);
        void OnSpecialKeyDown(int key, int x, int y);
        void OnSpecialKeyUp(int key, int x, int y);
        void OnMouseButton(int button, int state, int x, int y);
        void OnMouseMove(int x, int y);
        void OnMouseWheel(int wheel, int direction, int x, int y);

    private:
        InputManager();
        ~InputManager() = default;
        InputManager(const InputManager&) = delete;
        InputManager& operator=(const InputManager&) = delete;

        static constexpr size_t MAX_KEYS = 512;
        static constexpr size_t MAX_MOUSE_BUTTONS = 8;

        // 키 상태 (현재 프레임과 이전 프레임)
        std::bitset<MAX_KEYS> m_CurrentKeys;
        std::bitset<MAX_KEYS> m_PreviousKeys;

        // 마우스 버튼 상태
        std::bitset<MAX_MOUSE_BUTTONS> m_CurrentMouseButtons;
        std::bitset<MAX_MOUSE_BUTTONS> m_PreviousMouseButtons;

        // 마우스 위치 및 델타
        glm::vec2 m_MousePosition;
        glm::vec2 m_PreviousMousePosition;
        glm::vec2 m_MouseDelta;
        float m_MouseScroll;

        bool m_FirstMouseMove;
    };

    // 편의성을 위한 매크로
    #define CG_INPUT() CG::InputManager::GetInstance()
}
