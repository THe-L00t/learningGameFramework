#include "../pch.h"
#include "StateMachine.h"
#include <iostream>

namespace CG {

    StateMachine::StateMachine(Entity entity)
        : m_Entity(entity)
        , m_CurrentState(nullptr)
    {
    }

    void StateMachine::AddState(const std::string& name, std::shared_ptr<IState> state) {
        m_States[name] = state;
    }

    void StateMachine::ChangeState(const std::string& stateName) {
        auto it = m_States.find(stateName);
        if (it == m_States.end()) {
            std::cerr << "State not found: " << stateName << std::endl;
            return;
        }

        // 현재 State 종료
        if (m_CurrentState) {
            m_CurrentState->OnExit(m_Entity);
        }

        // 새 State로 전환
        m_CurrentState = it->second;
        m_CurrentState->OnEnter(m_Entity);
    }

    void StateMachine::Update(float deltaTime) {
        if (m_CurrentState) {
            m_CurrentState->OnUpdate(m_Entity, deltaTime);
        }
    }
}
