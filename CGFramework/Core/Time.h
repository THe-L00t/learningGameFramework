#pragma once
#include "../CGFrameworkAPI.h"
#include <chrono>

namespace CG {

    /**
     * @brief 시간 관리 클래스 (Singleton)
     *
     * 게임 루프의 델타 타임, FPS, 경과 시간 등을 관리합니다.
     * 실무에서는 Time 시스템을 통해 모든 시간 기반 로직을 처리합니다.
     */
    class CG_API Time {
    public:
        /**
         * @brief Time 인스턴스 반환 (Singleton Pattern)
         */
        static Time& GetInstance() {
            static Time instance;
            return instance;
        }

        /**
         * @brief 프레임 시작 시 호출 (매 프레임 업데이트)
         */
        void Update();

        /**
         * @brief 델타 타임 (초 단위)
         * @return 이전 프레임과 현재 프레임 사이의 시간 차이
         */
        inline float GetDeltaTime() const { return m_DeltaTime; }

        /**
         * @brief 게임 시작 후 경과 시간 (초 단위)
         */
        inline float GetElapsedTime() const { return m_ElapsedTime; }

        /**
         * @brief 현재 FPS
         */
        inline float GetFPS() const { return m_FPS; }

        /**
         * @brief 프레임 카운트
         */
        inline uint64_t GetFrameCount() const { return m_FrameCount; }

        /**
         * @brief 시간 스케일 설정 (슬로우 모션 등)
         * @param scale 1.0이 정상 속도, 0.5는 절반 속도
         */
        void SetTimeScale(float scale) { m_TimeScale = scale; }

        /**
         * @brief 스케일된 델타 타임 반환
         */
        inline float GetScaledDeltaTime() const { return m_DeltaTime * m_TimeScale; }

    private:
        Time();
        ~Time() = default;

        // Singleton - 복사 방지
        Time(const Time&) = delete;
        Time& operator=(const Time&) = delete;

        using Clock = std::chrono::high_resolution_clock;
        using TimePoint = std::chrono::time_point<Clock>;

        TimePoint m_StartTime;           // 게임 시작 시간
        TimePoint m_LastFrameTime;       // 이전 프레임 시간
        TimePoint m_CurrentFrameTime;    // 현재 프레임 시간

        float m_DeltaTime;               // 델타 타임 (초)
        float m_ElapsedTime;             // 경과 시간 (초)
        float m_FPS;                     // 현재 FPS
        float m_TimeScale;               // 시간 스케일
        uint64_t m_FrameCount;           // 프레임 카운트

        // FPS 계산용
        float m_FPSUpdateTimer;
        uint32_t m_FPSFrameCount;
    };

    // 편의성을 위한 매크로
    #define CG_TIME() CG::Time::GetInstance()
    #define CG_DELTA_TIME() CG::Time::GetInstance().GetDeltaTime()
    #define CG_SCALED_DELTA_TIME() CG::Time::GetInstance().GetScaledDeltaTime()
}
