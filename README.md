# ConsoleMVC

C++20 Console Application을 위한 MVC 패턴 PoC.  
반도체 시료 관리 시스템을 도메인 예시로 사용한다.

## 요구 사항

| 항목 | 버전 |
|------|------|
| Visual Studio | 2022 (v18+) |
| MSVC Toolset | v145 |
| C++ 표준 | C++20 |
| 대상 플랫폼 | Windows 10 x64 |

---

## 빌드

### Visual Studio GUI

1. `ConsoleMVC.slnx` 더블클릭으로 솔루션 열기
2. 상단 툴바에서 구성 `Debug` / 플랫폼 `x64` 선택
3. **빌드 > 솔루션 빌드** (`Ctrl+Shift+B`)

출력 파일: `x64\Debug\ConsoleMVC.exe`

### MSBuild CLI

```bat
"C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\MSBuild.exe" ^
    ConsoleMVC.slnx /p:Configuration=Debug /p:Platform=x64
```

---

## 실행

### Visual Studio에서 실행

빌드 후 **F5** (디버그) 또는 **Ctrl+F5** (디버그 없이 실행)

### 직접 실행

```bat
x64\Debug\ConsoleMVC.exe
```

실행하면 아래 메뉴가 반복 표시된다.

```
======== 반도체 시료 관리 시스템 ========
  1. 시료 목록 조회
  2. 시료 등록
  3. 시료 상세 조회
  4. 시료 정보 수정
  5. 시료 삭제
  0. 종료
=========================================
선택:
```

---

## 조작 예시

```
선택: 2                          ← 등록
시료 이름: WaferSampleA
종류 선택 (1:Wafer 2:Substrate 3:ThinFilm 4:Other): 1
[OK] 시료 #1 등록 완료.

선택: 1                          ← 목록 조회
ID   Name                     Type               Status             Date
----------------------------------------------------------------------------
1    WaferSampleA             Wafer(웨이퍼)      Registered(등록)   2026-06-12

선택: 3                          ← 상세 조회
조회할 시료 ID: 1
--- Sample #1 ---
  Name   : WaferSampleA
  Type   : Wafer(웨이퍼)
  Status : Registered(등록)
  Date   : 2026-06-12

선택: 4                          ← 수정
수정할 시료 ID: 1
새 이름 (현재: WaferSampleA): NewName
상태 선택 (1:Registered 2:InTest 3:Passed 4:Failed): 3
[OK] 시료 정보가 수정되었습니다.

선택: 5                          ← 삭제
삭제할 시료 ID: 1
[OK] 시료 #1 삭제 완료.

선택: 0                          ← 종료
[OK] 프로그램을 종료합니다.
```

---

## 테스트 (stdin 리다이렉션)

입력 파일을 만들어 전체 흐름을 한 번에 검증할 수 있다.

**`test_input.txt` 작성** (BOM 없는 UTF-8):

```
2
WaferSampleA
1
2
SubstrateSampleB
2
1
3
1
4
2
UpdatedName
3
1
5
2
0
```

각 줄의 의미:

| 입력 | 동작 |
|------|------|
| `2` | 시료 등록 |
| `WaferSampleA` / `1` | 이름, 종류(Wafer) |
| `2` | 시료 등록 |
| `SubstrateSampleB` / `2` | 이름, 종류(Substrate) |
| `1` | 목록 조회 |
| `3` / `1` | 상세 조회, ID=1 |
| `4` / `2` / `UpdatedName` / `3` | 수정: ID=2, 새 이름, 상태(Passed) |
| `1` | 목록 조회 (수정 반영 확인) |
| `5` / `2` | 삭제, ID=2 |
| `0` | 종료 |

**실행:**

```bat
x64\Debug\ConsoleMVC.exe < test_input.txt
```

> **주의:** `test_input.txt`는 반드시 BOM 없는 UTF-8로 저장해야 한다.  
> BOM이 있으면 첫 번째 `cin >> int` 파싱이 실패해 즉시 종료된다.

**PowerShell에서 BOM 없는 파일 생성:**

```powershell
$noBomUtf8 = New-Object System.Text.UTF8Encoding($false)
[System.IO.File]::WriteAllText("test_input.txt", (Get-Content test_input.txt -Raw), $noBomUtf8)
```
