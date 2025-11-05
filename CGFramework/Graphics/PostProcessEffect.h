#pragma once
#include "../CGFrameworkAPI.h"
#include <memory>

namespace CG {

    class Shader;
    class Mesh;

    /**
     * @brief Post Process Effect 기본 클래스
     *
     * 화면 전체에 적용되는 후처리 효과를 나타냅니다.
     * 실무에서는 블룸, SSAO, 모션 블러 등 다양한 효과를 구현합니다.
     */
    class CG_API PostProcessEffect {
    public:
        PostProcessEffect();
        virtual ~PostProcessEffect();

        /**
         * @brief 효과 초기화
         */
        virtual bool Initialize() = 0;

        /**
         * @brief 효과 적용
         * @param inputTexture 입력 텍스처
         * @param outputFBO 출력 프레임버퍼
         */
        virtual void Apply(uint32_t inputTexture, uint32_t outputFBO) = 0;

        /**
         * @brief 효과 활성화/비활성화
         */
        void SetEnabled(bool enabled) { m_Enabled = enabled; }
        bool IsEnabled() const { return m_Enabled; }

    protected:
        bool m_Enabled;
        std::shared_ptr<Shader> m_Shader;
        std::shared_ptr<Mesh> m_QuadMesh;
    };

    /**
     * @brief Horror Effect (공포 효과)
     *
     * 비네팅, 색상 왜곡, 노이즈, 화면 왜곡 등을 포함합니다.
     */
    class CG_API HorrorEffect : public PostProcessEffect {
    public:
        HorrorEffect();
        ~HorrorEffect() override = default;

        bool Initialize() override;
        void Apply(uint32_t inputTexture, uint32_t outputFBO) override;

        // 효과 파라미터
        float VignetteIntensity = 0.5f;      // 비네팅 강도
        float VignetteRadius = 0.8f;          // 비네팅 반경
        float ChromaticAberration = 0.005f;   // 색수차 강도
        float GlitchIntensity = 0.0f;         // 글리치 강도
        float NoiseIntensity = 0.05f;         // 노이즈 강도
        float Distortion = 0.0f;              // 화면 왜곡 강도
        float ColorShift = 0.0f;              // 색상 이동 강도
    };

    /**
     * @brief Post Process Manager
     *
     * 여러 Post Process Effect를 관리하고 적용합니다.
     */
    class CG_API PostProcessManager {
    public:
        static PostProcessManager& GetInstance() {
            static PostProcessManager instance;
            return instance;
        }

        /**
         * @brief 초기화
         */
        bool Initialize(uint32_t width, uint32_t height);

        /**
         * @brief Effect 추가
         */
        void AddEffect(std::shared_ptr<PostProcessEffect> effect);

        /**
         * @brief 모든 Effect 적용
         */
        void ApplyEffects(uint32_t inputTexture);

        /**
         * @brief 최종 텍스처 반환
         */
        uint32_t GetFinalTexture() const { return m_FinalTexture; }

        /**
         * @brief 화면 크기 변경
         */
        void Resize(uint32_t width, uint32_t height);

        /**
         * @brief FBO 시작 (렌더링을 FBO로 리다이렉트)
         */
        void BeginRender();

        /**
         * @brief FBO 종료 (기본 프레임버퍼로 복귀)
         */
        void EndRender();

    private:
        PostProcessManager() : m_SceneFBO(0), m_SceneTexture(0), m_FinalTexture(0), m_Width(0), m_Height(0) {}
        ~PostProcessManager();
        PostProcessManager(const PostProcessManager&) = delete;
        PostProcessManager& operator=(const PostProcessManager&) = delete;

        /**
         * @brief FBO 생성
         */
        bool CreateFramebuffer();

        std::vector<std::shared_ptr<PostProcessEffect>> m_Effects;
        uint32_t m_SceneFBO;
        uint32_t m_SceneTexture;
        uint32_t m_SceneRBO;
        uint32_t m_FinalTexture;
        uint32_t m_Width, m_Height;
    };

    #define CG_POSTPROCESS() CG::PostProcessManager::GetInstance()
}
