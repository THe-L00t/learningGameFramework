#pragma once
#include "../CGFrameworkAPI.h"
#include "../ECS/Entity.h"
#include <memory>
#include <unordered_map>
#include <string>

namespace CG {

    class StateMachine;

    /**
     * @brief State 기본 클래스
     *
     * FSM(Finite State Machine)의 State를 나타냅니다.
     * 실무에서는 State를 상속하여 다양한 AI 행동을 구현합니다.
     */
    class CG_API IState {
    public:
        virtual ~IState() = default;

        /**
         * @brief State 진입 시 호출
         */
        virtual void OnEnter(Entity entity) {}

        /**
         * @brief State 업데이트
         */
        virtual void OnUpdate(Entity entity, float deltaTime) = 0;

        /**
         * @brief State 종료 시 호출
         */
        virtual void OnExit(Entity entity) {}

        /**
         * @brief State 이름 반환
         */
        virtual std::string GetName() const = 0;
    };

    /**
     * @brief State Machine
     *
     * Entity의 AI 상태를 관리합니다.
     * Strategy Pattern과 State Pattern을 결합한 구조입니다.
     */
    class CG_API StateMachine {
    public:
        StateMachine(Entity entity);
        ~StateMachine() = default;

        /**
         * @brief State 추가
         */
        void AddState(const std::string& name, std::shared_ptr<IState> state);

        /**
         * @brief State 전환
         */
        void ChangeState(const std::string& stateName);

        /**
         * @brief State Machine 업데이트
         */
        void Update(float deltaTime);

        /**
         * @brief 현재 State 반환
         */
        inline IState* GetCurrentState() const { return m_CurrentState.get(); }

        /**
         * @brief 현재 State 이름 반환
         */
        inline std::string GetCurrentStateName() const {
            return m_CurrentState ? m_CurrentState->GetName() : "None";
        }

        /**
         * @brief Entity 반환
         */
        inline Entity GetEntity() const { return m_Entity; }

    private:
        Entity m_Entity;
        std::unordered_map<std::string, std::shared_ptr<IState>> m_States;
        std::shared_ptr<IState> m_CurrentState;
    };
}
