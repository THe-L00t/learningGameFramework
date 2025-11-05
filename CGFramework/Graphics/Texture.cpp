#include "../pch.h"
#include "Texture.h"
#include <GL/glew.h>

// stb_image 사용을 위한 define (나중에 구현 시 필요)
// #define STB_IMAGE_IMPLEMENTATION
// #include <stb_image.h>

namespace CG {

    Texture::Texture()
        : m_TextureID(0)
        , m_Width(0)
        , m_Height(0)
        , m_Channels(0)
        , m_Type(TextureType::Diffuse)
    {
    }

    Texture::~Texture() {
        if (m_TextureID != 0) {
            glDeleteTextures(1, &m_TextureID);
        }
    }

    bool Texture::LoadFromFile(const std::string& path, bool flipVertically) {
        m_Path = path;

        // TODO: stb_image를 사용하여 이미지 로드
        // 현재는 기본 텍스처 생성

        // 기본 white 텍스처 생성
        unsigned char data[] = { 255, 255, 255, 255 };
        return LoadFromMemory(data, 1, 1, 4);
    }

    bool Texture::LoadFromMemory(unsigned char* data, int width, int height, int channels) {
        m_Width = width;
        m_Height = height;
        m_Channels = channels;

        glGenTextures(1, &m_TextureID);
        glBindTexture(GL_TEXTURE_2D, m_TextureID);

        // 텍스처 파라미터 설정
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // 텍스처 포맷 결정
        GLenum format = GL_RGB;
        if (channels == 1)
            format = GL_RED;
        else if (channels == 3)
            format = GL_RGB;
        else if (channels == 4)
            format = GL_RGBA;

        // 텍스처 데이터 업로드
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glBindTexture(GL_TEXTURE_2D, 0);

        return true;
    }

    void Texture::Bind(uint32_t slot) const {
        glActiveTexture(GL_TEXTURE0 + slot);
        glBindTexture(GL_TEXTURE_2D, m_TextureID);
    }

    void Texture::Unbind() const {
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void Texture::SetFilter(TextureFilter minFilter, TextureFilter magFilter) {
        glBindTexture(GL_TEXTURE_2D, m_TextureID);

        // Min filter 설정
        GLenum glMinFilter = GL_LINEAR;
        switch (minFilter) {
        case TextureFilter::Nearest: glMinFilter = GL_NEAREST; break;
        case TextureFilter::Linear: glMinFilter = GL_LINEAR; break;
        case TextureFilter::NearestMipmapNearest: glMinFilter = GL_NEAREST_MIPMAP_NEAREST; break;
        case TextureFilter::LinearMipmapNearest: glMinFilter = GL_LINEAR_MIPMAP_NEAREST; break;
        case TextureFilter::NearestMipmapLinear: glMinFilter = GL_NEAREST_MIPMAP_LINEAR; break;
        case TextureFilter::LinearMipmapLinear: glMinFilter = GL_LINEAR_MIPMAP_LINEAR; break;
        }
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, glMinFilter);

        // Mag filter 설정
        GLenum glMagFilter = GL_LINEAR;
        switch (magFilter) {
        case TextureFilter::Nearest: glMagFilter = GL_NEAREST; break;
        case TextureFilter::Linear: glMagFilter = GL_LINEAR; break;
        default: break;
        }
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, glMagFilter);

        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void Texture::SetWrap(TextureWrap wrapS, TextureWrap wrapT) {
        glBindTexture(GL_TEXTURE_2D, m_TextureID);

        // S축 래핑
        GLenum glWrapS = GL_REPEAT;
        switch (wrapS) {
        case TextureWrap::Repeat: glWrapS = GL_REPEAT; break;
        case TextureWrap::MirroredRepeat: glWrapS = GL_MIRRORED_REPEAT; break;
        case TextureWrap::ClampToEdge: glWrapS = GL_CLAMP_TO_EDGE; break;
        case TextureWrap::ClampToBorder: glWrapS = GL_CLAMP_TO_BORDER; break;
        }
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, glWrapS);

        // T축 래핑
        GLenum glWrapT = GL_REPEAT;
        switch (wrapT) {
        case TextureWrap::Repeat: glWrapT = GL_REPEAT; break;
        case TextureWrap::MirroredRepeat: glWrapT = GL_MIRRORED_REPEAT; break;
        case TextureWrap::ClampToEdge: glWrapT = GL_CLAMP_TO_EDGE; break;
        case TextureWrap::ClampToBorder: glWrapT = GL_CLAMP_TO_BORDER; break;
        }
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, glWrapT);

        glBindTexture(GL_TEXTURE_2D, 0);
    }
}
