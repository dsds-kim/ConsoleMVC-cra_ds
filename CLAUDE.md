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

### 예상 디렉터리 구조

```
ConsoleMVC/
├── Model/          # 데이터 구조, 비즈니스 로직, 도메인 객체
├── View/           # 콘솔 출력 렌더링 (std::cout 기반)
├── Controller/     # 사용자 입력 처리, 애플리케이션 흐름 제어
└── main.cpp        # 진입점 - Controller 생성 및 실행 루프 시작
```

### 핵심 설계 결정

- **Model**: 순수 데이터 + 로직, I/O 없음, STL 컨테이너(`std::vector`, `std::map` 등) 사용
- **View**: `std::cout`으로만 출력, 입력 받지 않음, Model 참조(또는 복사본)를 받아 렌더링
- **Controller**: `std::cin`으로 입력 수신, Model을 변경하고 View 호출, 메인 루프 소유
- C++20 기능 적극 활용 (범위 기반 알고리즘, `std::format`, structured bindings 등)

### PoC 범위

이 프로젝트는 프레임워크 검증용 PoC이므로 다음에 집중한다:
- MVC 레이어 간 인터페이스 설계 (추상 기반 클래스 또는 컨셉)
- 메뉴 기반 Console UI 구동 패턴
- CRUD 흐름이 MVC를 통해 어떻게 흐르는지 검증
