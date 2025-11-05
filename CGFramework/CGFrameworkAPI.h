#pragma once

// DLL Export/Import 매크로 정의
#ifdef CGFRAMEWORK_EXPORTS
    #define CG_API __declspec(dllexport)
#else
    #define CG_API __declspec(dllimport)
#endif

// 플랫폼 정의
#ifdef _WIN32
    #define CG_PLATFORM_WINDOWS
#endif

// 디버그 매크로
#ifdef _DEBUG
    #define CG_DEBUG
    #define CG_ENABLE_ASSERTS
#endif

// Assert 매크로
#ifdef CG_ENABLE_ASSERTS
    #include <cassert>
    #define CG_ASSERT(x, msg) assert((x) && msg)
#else
    #define CG_ASSERT(x, msg)
#endif

// 로그 매크로 (추후 Logger와 연동)
#define CG_LOG_INFO(...)
#define CG_LOG_WARN(...)
#define CG_LOG_ERROR(...)

// 유틸리티 매크로
#define CG_BIT(x) (1 << x)
#define CG_BIND_EVENT_FN(fn) std::bind(&fn, this, std::placeholders::_1)

// 메모리 관리를 위한 스마트 포인터 별칭
#include <memory>
namespace CG {
    template<typename T>
    using Scope = std::unique_ptr<T>;

    template<typename T, typename ... Args>
    constexpr Scope<T> CreateScope(Args&& ... args) {
        return std::make_unique<T>(std::forward<Args>(args)...);
    }

    template<typename T>
    using Ref = std::shared_ptr<T>;

    template<typename T, typename ... Args>
    constexpr Ref<T> CreateRef(Args&& ... args) {
        return std::make_shared<T>(std::forward<Args>(args)...);
    }
}
