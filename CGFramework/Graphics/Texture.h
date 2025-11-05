#pragma once
#include "../CGFrameworkAPI.h"
#include <string>

namespace CG {

    /**
     * @brief 텍스처 타입
     */
    enum class TextureType {
        Diffuse,
        Specular,
        Normal,
        Height,
        Ambient,
        Emissive
    };

    /**
     * @brief 텍스처 필터링 모드
     */
    enum class TextureFilter {
        Nearest,
        Linear,
        NearestMipmapNearest,
        LinearMipmapNearest,
        NearestMipmapLinear,
        LinearMipmapLinear
    };

    /**
     * @brief 텍스처 래핑 모드
     */
    enum class TextureWrap {
        Repeat,
        MirroredRepeat,
        ClampToEdge,
        ClampToBorder
    };

    /**
     * @brief 텍스처 클래스
     *
     * OpenGL 텍스처를 관리합니다.
     * 실무에서는 텍스처 스트리밍, 압축, 아틀라스 등을 사용합니다.
     */
    class CG_API Texture {
    public:
        Texture();
        ~Texture();

        /**
         * @brief 파일에서 텍스처 로드
         */
        bool LoadFromFile(const std::string& path, bool flipVertically = true);

        /**
         * @brief 메모리에서 텍스처 생성
         */
        bool LoadFromMemory(unsigned char* data, int width, int height, int channels);

        /**
         * @brief 텍스처 바인딩
         * @param slot 텍스처 슬롯 (0-31)
         */
        void Bind(uint32_t slot = 0) const;

        /**
         * @brief 텍스처 언바인딩
         */
        void Unbind() const;

        /**
         * @brief 텍스처 ID 반환
         */
        inline uint32_t GetTextureID() const { return m_TextureID; }

        /**
         * @brief 텍스처 크기 반환
         */
        inline int GetWidth() const { return m_Width; }
        inline int GetHeight() const { return m_Height; }

        /**
         * @brief 텍스처 필터링 설정
         */
        void SetFilter(TextureFilter minFilter, TextureFilter magFilter);

        /**
         * @brief 텍스처 래핑 설정
         */
        void SetWrap(TextureWrap wrapS, TextureWrap wrapT);

        /**
         * @brief 텍스처 타입 설정
         */
        void SetType(TextureType type) { m_Type = type; }
        TextureType GetType() const { return m_Type; }

        /**
         * @brief 유효한 텍스처인지 확인
         */
        inline bool IsValid() const { return m_TextureID != 0; }

    private:
        uint32_t m_TextureID;
        int m_Width;
        int m_Height;
        int m_Channels;
        TextureType m_Type;
        std::string m_Path;
    };
}
