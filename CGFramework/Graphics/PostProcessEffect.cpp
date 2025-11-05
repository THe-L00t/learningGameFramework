#include "../pch.h"
#include "PostProcessEffect.h"
#include "Shader.h"
#include "Mesh.h"
#include "../Core/Time.h"
#include <GL/glew.h>
#include <iostream>

namespace CG {

    // ========== PostProcessEffect ==========

    PostProcessEffect::PostProcessEffect()
        : m_Enabled(true)
    {
        m_QuadMesh = Mesh::CreateQuad();
    }

    PostProcessEffect::~PostProcessEffect() {
    }

    // ========== HorrorEffect ==========

    HorrorEffect::HorrorEffect()
        : PostProcessEffect()
    {
    }

    bool HorrorEffect::Initialize() {
        // Horror 셰이더 생성 (인라인으로 정의)
        const char* vertexShaderSource = R"(
            #version 330 core
            layout (location = 0) in vec3 aPos;
            layout (location = 2) in vec2 aTexCoords;

            out vec2 TexCoords;

            void main() {
                TexCoords = aTexCoords;
                gl_Position = vec4(aPos, 1.0);
            }
        )";

        const char* fragmentShaderSource = R"(
            #version 330 core
            out vec4 FragColor;
            in vec2 TexCoords;

            uniform sampler2D screenTexture;
            uniform float u_Time;
            uniform float u_VignetteIntensity;
            uniform float u_VignetteRadius;
            uniform float u_ChromaticAberration;
            uniform float u_GlitchIntensity;
            uniform float u_NoiseIntensity;
            uniform float u_Distortion;
            uniform float u_ColorShift;

            // 랜덤 함수
            float random(vec2 st) {
                return fract(sin(dot(st.xy, vec2(12.9898, 78.233))) * 43758.5453123);
            }

            void main() {
                vec2 uv = TexCoords;

                // 1. 화면 왜곡 (Distortion)
                vec2 center = vec2(0.5, 0.5);
                vec2 offset = uv - center;
                float dist = length(offset);
                uv += offset * dist * u_Distortion * sin(u_Time * 2.0);

                // 2. 글리치 효과
                if (u_GlitchIntensity > 0.0) {
                    float glitch = step(0.98, random(vec2(u_Time * 0.1, floor(uv.y * 10.0))));
                    uv.x += (random(vec2(u_Time)) - 0.5) * u_GlitchIntensity * glitch;
                }

                // 3. 색수차 (Chromatic Aberration)
                vec2 rOffset = vec2(u_ChromaticAberration, 0.0);
                vec2 bOffset = vec2(-u_ChromaticAberration, 0.0);
                float r = texture(screenTexture, uv + rOffset).r;
                float g = texture(screenTexture, uv).g;
                float b = texture(screenTexture, uv + bOffset).b;
                vec3 color = vec3(r, g, b);

                // 4. 색상 이동 (Color Shift)
                color.r += sin(u_Time * 2.0) * u_ColorShift;
                color.b += cos(u_Time * 1.5) * u_ColorShift;

                // 5. 노이즈
                float noise = random(uv + u_Time) * u_NoiseIntensity;
                color += noise;

                // 6. 비네팅 (Vignetting)
                vec2 vignetteUV = TexCoords - center;
                float vignette = 1.0 - smoothstep(u_VignetteRadius, u_VignetteRadius + 0.3, length(vignetteUV));
                vignette = mix(1.0, vignette, u_VignetteIntensity);
                color *= vignette;

                FragColor = vec4(color, 1.0);
            }
        )";

        m_Shader = std::make_shared<Shader>();
        return m_Shader->LoadFromSource(vertexShaderSource, fragmentShaderSource);
    }

    void HorrorEffect::Apply(uint32_t inputTexture, uint32_t outputFBO) {
        if (!m_Enabled || !m_Shader->IsValid()) {
            return;
        }

        glBindFramebuffer(GL_FRAMEBUFFER, outputFBO);
        glClear(GL_COLOR_BUFFER_BIT);

        m_Shader->Bind();
        m_Shader->SetInt("screenTexture", 0);
        m_Shader->SetFloat("u_Time", Time::GetInstance().GetElapsedTime());
        m_Shader->SetFloat("u_VignetteIntensity", VignetteIntensity);
        m_Shader->SetFloat("u_VignetteRadius", VignetteRadius);
        m_Shader->SetFloat("u_ChromaticAberration", ChromaticAberration);
        m_Shader->SetFloat("u_GlitchIntensity", GlitchIntensity);
        m_Shader->SetFloat("u_NoiseIntensity", NoiseIntensity);
        m_Shader->SetFloat("u_Distortion", Distortion);
        m_Shader->SetFloat("u_ColorShift", ColorShift);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, inputTexture);

        m_QuadMesh->Draw(m_Shader);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    // ========== PostProcessManager ==========

    PostProcessManager::~PostProcessManager() {
        if (m_SceneFBO != 0) {
            glDeleteFramebuffers(1, &m_SceneFBO);
            glDeleteTextures(1, &m_SceneTexture);
            glDeleteRenderbuffers(1, &m_SceneRBO);
        }
    }

    bool PostProcessManager::Initialize(uint32_t width, uint32_t height) {
        m_Width = width;
        m_Height = height;
        return CreateFramebuffer();
    }

    bool PostProcessManager::CreateFramebuffer() {
        // FBO 생성
        glGenFramebuffers(1, &m_SceneFBO);
        glBindFramebuffer(GL_FRAMEBUFFER, m_SceneFBO);

        // 텍스처 생성
        glGenTextures(1, &m_SceneTexture);
        glBindTexture(GL_TEXTURE_2D, m_SceneTexture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, m_Width, m_Height, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_SceneTexture, 0);

        // Renderbuffer 생성 (depth/stencil)
        glGenRenderbuffers(1, &m_SceneRBO);
        glBindRenderbuffer(GL_RENDERBUFFER, m_SceneRBO);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, m_Width, m_Height);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_SceneRBO);

        // FBO 완성도 체크
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            std::cerr << "Framebuffer is not complete!" << std::endl;
            return false;
        }

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        m_FinalTexture = m_SceneTexture;
        return true;
    }

    void PostProcessManager::AddEffect(std::shared_ptr<PostProcessEffect> effect) {
        m_Effects.push_back(effect);
    }

    void PostProcessManager::ApplyEffects(uint32_t inputTexture) {
        uint32_t currentTexture = inputTexture;

        for (auto& effect : m_Effects) {
            if (effect->IsEnabled()) {
                effect->Apply(currentTexture, 0); // TODO: Ping-pong FBO 구현
                // 현재는 기본 프레임버퍼에 직접 렌더링
            }
        }

        m_FinalTexture = currentTexture;
    }

    void PostProcessManager::Resize(uint32_t width, uint32_t height) {
        m_Width = width;
        m_Height = height;

        // 기존 FBO 삭제
        if (m_SceneFBO != 0) {
            glDeleteFramebuffers(1, &m_SceneFBO);
            glDeleteTextures(1, &m_SceneTexture);
            glDeleteRenderbuffers(1, &m_SceneRBO);
        }

        // 새로운 크기로 재생성
        CreateFramebuffer();
    }

    void PostProcessManager::BeginRender() {
        glBindFramebuffer(GL_FRAMEBUFFER, m_SceneFBO);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void PostProcessManager::EndRender() {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }
}
