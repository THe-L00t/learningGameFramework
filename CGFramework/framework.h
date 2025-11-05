#pragma once

#define WIN32_LEAN_AND_MEAN             // 거의 사용되지 않는 내용을 Windows 헤더에서 제외합니다.
// Windows 헤더 파일
#include <windows.h>

// CGFramework API
#include "CGFrameworkAPI.h"

// Core 시스템
#include "Core/Time.h"
#include "Core/Window.h"
#include "Core/Application.h"

// Graphics 시스템
#include "Graphics/Shader.h"
#include "Graphics/Mesh.h"
#include "Graphics/Texture.h"
#include "Graphics/Camera.h"
#include "Graphics/PostProcessEffect.h"

// ECS 시스템
#include "ECS/Entity.h"
#include "ECS/Component.h"
#include "ECS/EntityManager.h"

// AI 시스템
#include "AI/StateMachine.h"

// Input 시스템
#include "Input/InputManager.h"
