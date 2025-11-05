# Professor Chase - 3D Horror Game

OpenGL 기반 3D 호러 게임 프로젝트입니다. 커스텀 게임 프레임워크(CGFramework)를 사용하여 개발되었습니다.

## 프로젝트 구조

```
practiceFramework/
├── CGFramework/          # 게임 프레임워크 (DLL)
│   ├── Core/            # 핵심 시스템 (Application, Window, Time)
│   ├── Graphics/        # 렌더링 시스템 (Shader, Mesh, Camera, PostProcess)
│   ├── ECS/             # Entity Component System
│   ├── AI/              # AI 시스템 (Finite State Machine)
│   ├── Input/           # 입력 관리
│   └── framework.h      # 메인 헤더 파일
│
└── Project1/            # 게임 프로젝트
    ├── Game/            # 게임 로직
    │   ├── GameManager  # 게임 매니저
    │   ├── Player       # 플레이어 컨트롤러
    │   ├── ProfessorAI  # 교수님 AI (FSM)
    │   ├── Building     # 3층 건물 레벨
    │   └── PhoneUI      # 핸드폰 UI 시스템
    └── main.cpp         # 게임 진입점
```

## 주요 기능

### CGFramework (게임 프레임워크)

#### 1. **Core System**
- `Application`: 게임 엔진 진입점 및 메인 루프 관리
- `Window`: FreeGLUT 기반 윈도우 관리
- `Time`: 델타 타임, FPS, 경과 시간 관리

#### 2. **Graphics System**
- `Shader`: OpenGL 셰이더 컴파일 및 관리
- `Mesh`: 3D 메시 데이터 (Cube, Sphere, Plane, Quad)
- `Texture`: 텍스처 로딩 및 관리
- `Camera`: 1인칭 FPS 카메라
- `PostProcessEffect`: 공포 효과 (비네팅, 색상 왜곡, 노이즈, 글리치)

#### 3. **ECS (Entity Component System)**
- `Entity`: 게임 오브젝트 ID
- `Component`: 다양한 컴포넌트 (Transform, Mesh, Rigidbody, AI 등)
- `EntityManager`: Entity 및 Component 관리

#### 4. **AI System**
- `StateMachine`: Finite State Machine 구현
- `IState`: State 인터페이스

#### 5. **Input System**
- 키보드 및 마우스 입력 관리
- 키 눌림, 방금 눌림, 떼어짐 감지

### Project1 (게임)

#### 게임 개요
- **장르**: 3D 호러 게임
- **목표**: 3층 대학 건물 안에서 3명의 교수님을 모두 잡기
- **시점**: 1인칭

#### 주요 시스템

1. **Player Controller**
   - WASD: 이동
   - Shift: 달리기
   - Mouse: 시점 회전
   - E: 상호작용 (교수님 잡기)
   - P: 핸드폰 UI 토글

2. **Professor AI (FSM)**
   - Idle: 대기 상태
   - Patrol: 순찰 상태
   - Flee: 플레이어로부터 도망
   - 도망 중 과제를 떨어뜨림

3. **Building System**
   - 3층 대학 건물
   - 복도와 교실 구조
   - 프로시저럴 생성

4. **Phone UI System**
   - 멀티 뷰포트 사용
   - 맵 보기
   - 과제 업로드

5. **Horror Effects**
   - 비네팅 (화면 어둠)
   - 색상 왜곡 (Chromatic Aberration)
   - 노이즈/그레인
   - 화면 왜곡/글리치
   - 교수님과의 거리에 따라 강도 조절

## 빌드 방법

### 필요 사항

1. **Visual Studio 2022** (v143)
2. **Windows 10 SDK**
3. **FreeGLUT** 라이브러리
4. **GLEW** 라이브러리
5. **GLM** (헤더 온리 라이브러리)

### 라이브러리 설정

#### 1. FreeGLUT 및 GLEW 설치
- Visual Studio 프로젝트 속성에서 다음을 설정:
  - **C/C++ > 일반 > 추가 포함 디렉터리**: GLUT 및 GLEW 헤더 경로
  - **링커 > 일반 > 추가 라이브러리 디렉터리**: GLUT 및 GLEW 라이브러리 경로
  - **링커 > 입력 > 추가 종속성**: `freeglut.lib`, `glew32.lib`

#### 2. GLM 설치
- GLM은 헤더 온리 라이브러리입니다.
- GitHub에서 다운로드: https://github.com/g-truc/glm
- 프로젝트 속성 > C/C++ > 일반 > 추가 포함 디렉터리에 GLM 경로 추가

### 빌드 순서

1. **CGFramework 프로젝트 빌드**
   - CGFramework는 DLL로 빌드됩니다.
   - 빌드 후 `CGFramework.dll`과 `CGFramework.lib`가 생성됩니다.

2. **Project1 빌드**
   - Project1은 CGFramework를 참조합니다.
   - 빌드 후 `CGFramework.dll`을 실행 파일과 같은 디렉터리에 복사해야 합니다.

3. **실행**
   - `Project1.exe`를 실행합니다.

## 디자인 패턴

프로젝트에서 사용된 주요 디자인 패턴:

1. **Singleton Pattern**: Application, Time, InputManager, EntityManager
2. **Entity Component System (ECS)**: 유연한 게임 오브젝트 구조
3. **State Pattern**: AI FSM (Finite State Machine)
4. **Factory Pattern**: Mesh 생성 (CreateCube, CreateSphere 등)
5. **Observer Pattern**: 이벤트 시스템 (향후 확장)
6. **Strategy Pattern**: AI 행동 전략

## 게임 컨트롤

```
WASD        - 이동
Shift       - 달리기
Mouse       - 시점 회전
Space       - 위로 이동 (디버그)
Ctrl        - 아래로 이동 (디버그)
E           - 상호작용 (교수님 잡기)
P           - 핸드폰 UI 토글
1           - 핸드폰: 맵 화면
2           - 핸드폰: 과제 화면
ESC         - 게임 종료
```

## 확장 가능한 기능

현재 기본 구조가 완성되었으며, 다음 기능들을 추가할 수 있습니다:

### 단기 확장
1. **충돌 감지 시스템**: BoxCollider를 사용한 벽 충돌
2. **과제 오브젝트**: 교수님이 떨어뜨린 과제 수집
3. **사운드 시스템**: 배경음악, 효과음
4. **조명 시스템**: 동적 조명 및 그림자
5. **파티클 시스템**: 먼지, 안개 효과

### 중기 확장
1. **애니메이션 시스템**: 교수님 및 플레이어 애니메이션
2. **AI 개선**: A* Pathfinding, 더 복잡한 행동
3. **UI 개선**: HUD, 미니맵, 인벤토리
4. **세이브/로드 시스템**: 게임 진행 저장
5. **다양한 레벨**: 여러 건물, 다양한 구조

### 장기 확장
1. **스크립팅 시스템**: Lua 또는 C# 스크립팅
2. **네트워크 멀티플레이어**: 협동 모드
3. **에디터**: 레벨 에디터, 비주얼 스크립팅
4. **고급 렌더링**: PBR, IBL, Screen Space Reflections
5. **VR 지원**: OpenVR/OpenXR 통합

## 코드 스타일

- **C++ 최신 기능**: C++17/20 활용
- **스마트 포인터**: `std::unique_ptr`, `std::shared_ptr` 사용
- **STL 적극 활용**: `std::vector`, `std::unordered_map` 등
- **실무 스타일**: 명확한 네이밍, 주석, 구조화된 코드

## 참고 자료

- OpenGL: https://learnopengl.com/
- GLM: https://github.com/g-truc/glm
- Game Programming Patterns: https://gameprogrammingpatterns.com/
- ECS Architecture: https://austinmorlan.com/posts/entity_component_system/

## 라이선스

이 프로젝트는 교육 목적으로 제작되었습니다.

---

**개발자**: Claude Code & User
**날짜**: 2025
**기술 스택**: C++, OpenGL 3.3+, FreeGLUT, GLEW, GLM
