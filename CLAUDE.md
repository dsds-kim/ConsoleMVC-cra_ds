# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## 프로젝트 개요

Console Application을 위한 MVC 패턴 skeleton 코드를 구현하는 PoC 프로젝트. 반도체 시료 관리 시스템을 도메인 예시로 사용하며, 재사용 가능한 C++ MVC 프레임워크 구조를 목표로 한다.

## 빌드

**IDE**: Visual Studio 2022 (`ConsoleMVC.slnx` 솔루션 파일 열기)

**CLI 빌드** (MSBuild):
```
msbuild ConsoleMVC.slnx /p:Configuration=Debug /p:Platform=x64
msbuild ConsoleMVC.slnx /p:Configuration=Release /p:Platform=x64
```

**빌드 출력**: `x64/Debug/` 또는 `x64/Release/` 디렉터리에 `ConsoleMVC.exe` 생성

**컴파일러 설정**:
- C++20 (`stdcpp20`), MSVC v145 toolset
- 경고 레벨 3, SDL 보안 검사 활성화, Conformance mode 활성화
- Unicode 문자셋
- Debug: 세그먼트 힙 활성화 / Release: 함수 레벨 링킹 + 인트린식 함수 최적화

## 아키텍처

### MVC 레이어 분리 원칙

이 프로젝트는 Console 애플리케이션을 위한 MVC 골격 코드를 설계하는 것이 목적이므로, 세 레이어 간 의존성 방향이 핵심이다:

```
Controller → Model  (Controller가 Model을 조작)
Controller → View   (Controller가 View에 렌더링 요청)
View       → Model  (View가 Model 데이터를 읽어 출력)
Model      ← (외부 의존성 없음)
```

### 디렉터리 구조 (ConsoleMVC/ 하위)

```
ConsoleMVC/
├── main.cpp                        # 진입점: repo/view/controller 생성 후 run()
├── Model/
│   ├── Sample.h                    # 도메인 구조체 + SampleType/SampleStatus enum
│   ├── SampleRepository.h/.cpp     # 인메모리 CRUD 저장소
├── View/
│   ├── IView.h                     # 추상 인터페이스 (showMainMenu/showMessage/showError)
│   └── SampleView.h/.cpp           # 콘솔 출력 전담 (std::cout + std::format)
└── Controller/
    ├── IController.h               # 추상 인터페이스 (run())
    └── SampleController.h/.cpp     # 메인 루프, 입력 파싱, Model/View 조율
```

### 핵심 설계 결정

- **Model**: 순수 데이터(`Sample` struct) + CRUD 로직(`SampleRepository`), I/O 없음
- **View**: `std::cout`/`std::format` 출력만, 입력(`std::cin`) 사용 금지, Model 데이터를 인자로 받아 렌더링
- **Controller**: `std::cin` 입력 수신, Model 변경 후 View 호출, 메인 루프 소유
- `SampleController::readInt()` / `readLine()`: 입력 헬퍼는 Controller 내부에 유지 (View로 이동하지 않는다)
- `main.cpp`에서 `SetConsoleOutputCP(CP_UTF8)` 호출로 한글 콘솔 출력 처리

### 확장 방법

새 도메인 추가 시 같은 패턴 반복:
1. `Model/Foo.h` + `Model/FooRepository.h/.cpp`
2. `View/FooView.h/.cpp` (`IView` 상속)
3. `Controller/FooController.h/.cpp` (`IController` 상속)
4. `main.cpp`에서 연결
