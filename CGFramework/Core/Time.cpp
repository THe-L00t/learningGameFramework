#include "../pch.h"
#include "Time.h"

namespace CG {

    Time::Time()
        : m_DeltaTime(0.0f)
        , m_ElapsedTime(0.0f)
        , m_FPS(0.0f)
        , m_TimeScale(1.0f)
        , m_FrameCount(0)
        , m_FPSUpdateTimer(0.0f)
        , m_FPSFrameCount(0)
    {
        m_StartTime = Clock::now();
        m_LastFrameTime = m_StartTime;
        m_CurrentFrameTime = m_StartTime;
    }

    void Time::Update() {
        m_CurrentFrameTime = Clock::now();

        // 델타 타임 계산 (초 단위)
        std::chrono::duration<float> deltaTimeDuration = m_CurrentFrameTime - m_LastFrameTime;
        m_DeltaTime = deltaTimeDuration.count();

        // 너무 큰 델타 타임 방지 (프레임 드랍 대응)
        if (m_DeltaTime > 0.1f) {
            m_DeltaTime = 0.1f;
        }

        // 경과 시간 계산
        std::chrono::duration<float> elapsedDuration = m_CurrentFrameTime - m_StartTime;
        m_ElapsedTime = elapsedDuration.count();

        // FPS 계산 (1초마다 업데이트)
        m_FPSUpdateTimer += m_DeltaTime;
        m_FPSFrameCount++;

        if (m_FPSUpdateTimer >= 1.0f) {
            m_FPS = static_cast<float>(m_FPSFrameCount) / m_FPSUpdateTimer;
            m_FPSUpdateTimer = 0.0f;
            m_FPSFrameCount = 0;
        }

        // 다음 프레임을 위한 업데이트
        m_LastFrameTime = m_CurrentFrameTime;
        m_FrameCount++;
    }
}
