# MagicSquare C++ Cursor Rules 작성 보고서

## 1. 작업 개요

- 작업 일자: 2026-05-18
- 대상 경로: 프로젝트 루트 `.cursorrules`
- 목적: MagicSquare C++ 프로젝트에서 Cursor 에이전트가 일관된 아키텍처, 코딩 스타일, TDD 흐름을 따르도록 단일 규칙 파일을 작성한다.

## 2. 작성 결과

프로젝트 루트에 `.cursorrules` 파일을 생성했다. 사용자가 제공한 YAML 형태의 정책 구조를 유지하되, Python 프로젝트 기준으로 작성되어 있던 항목을 C++ 프로젝트 기준으로 변환했다.

주요 변환 내용은 다음과 같다.

- `project.language`를 `Python`에서 `C++`로 변경
- Python/pytest/Black/isort 중심 규칙을 C++/C++ 테스트 프레임워크/clang-format 중심 규칙으로 변경
- ECB(Entity-Control-Boundary) 아키텍처 규칙은 유지
- TDD의 Red-Green-Refactor 단계 규칙은 유지
- 금지 패턴을 C++ 문맥에 맞게 조정
- 권장 디렉터리 구조를 `include/`, `src/`, `tests/` 기반 C++ 구조로 변경

## 3. 핵심 정책 요약

### 3.1 프로젝트 기준

MagicSquare는 마방진 도메인을 ECB 3계층으로 분리하는 C++ 프로젝트로 정의했다. 목표는 모듈 경계를 유지하고, 테스트와 커버리지 기준을 지키며, 명시적 타입·문서화·포매터 기준을 일관되게 적용하는 것이다.

### 3.2 코드 스타일

- C++ 표준은 `C++17+` 기준으로 설정했다.
- C++ Core Guidelines와 프로젝트 로컬 스타일을 우선한다.
- public API에서는 `auto` 남용을 금지하고 명시적 타입 사용을 권장한다.
- public 클래스와 함수에는 간결한 주석 또는 Doxygen 스타일 문서화를 요구한다.
- 포매터는 `clang-format`을 사용하며, 저장소에 `.clang-format`이 있으면 해당 설정을 우선한다.

### 3.3 아키텍처

ECB 계층은 다음 책임으로 구분했다.

- `boundary`: UI, API, CLI 등 외부 입출력 담당
- `control`: 유스케이스, 애플리케이션 서비스, 워크플로 조합 담당
- `entity`: 도메인 데이터, 불변식, 순수 도메인 규칙 담당

의존성 방향은 항상 안쪽 도메인을 향해야 한다. 허용 방향은 `boundary -> control -> entity`와 `control -> entity`이며, `entity`가 외부 계층에 의존하거나 `control`이 boundary 구현체에 직접 의존하는 것은 금지했다.

### 3.4 TDD 규칙

TDD는 Red, Green, Refactor 단계별 책임을 분리했다.

- Red: 실패하는 테스트를 먼저 작성하고 의도된 실패를 확인한다.
- Green: 테스트를 통과시키는 최소 구현만 작성한다.
- Refactor: 외부 동작을 유지한 채 설계와 가독성을 개선한다.

각 단계에서는 범위 밖 작업, 테스트 약화, 불필요한 구조 변경을 금지했다.

### 3.5 테스트 기준

- 테스트 프레임워크는 GoogleTest 또는 Catch2 등 저장소에서 채택한 C++ 테스트 프레임워크를 따르도록 했다.
- 테스트 실행은 CTest 또는 저장소의 정의된 명령을 기준으로 한다.
- 테스트 작성 패턴은 AAA(Arrange-Act-Assert)를 따른다.
- 최소 커버리지 기준은 `80%`로 설정했다.
- 테스트 파일명은 `*_test.cpp` 또는 `*_tests.cpp` 접미사를 사용하도록 했다.

### 3.6 금지 항목

다음 항목을 새로 만들지 않도록 명시했다.

- 프로덕션 경로에 남은 디버깅용 `std::cout` 또는 `std::cerr`
- 의미 없는 매직 넘버와 문자열 하드코딩
- 무분별한 `catch(...)` 또는 광범위 예외 처리
- public API에서 불명확한 `auto` 반환 타입 남용
- `entity` 또는 `control`이 boundary 구체 프레임워크에 직접 의존하는 구조

## 4. 권장 파일 구조

`.cursorrules`에는 C++ 프로젝트에 맞는 개념적 디렉터리 구조를 제시했다.

```text
include/magicsquare/
├── boundary/
├── control/
└── entity/

src/
├── boundary/
├── control/
└── entity/

tests/
├── boundary/
├── control/
└── entity/
```

실제 네임스페이스와 디렉터리 이름은 저장소 상황에 맞게 조정 가능하지만, ECB 3분할과 테스트 미러 구조는 유지하도록 했다.

## 5. 기대 효과

이번 `.cursorrules` 작성으로 Cursor 에이전트는 이후 작업에서 다음 기준을 우선 적용할 수 있다.

- C++ 프로젝트로서의 언어·테스트·포매터 기준
- ECB 계층별 책임과 의존성 방향
- Red-Green-Refactor 단계별 변경 범위
- public API의 명시성과 문서화 기준
- 금지 패턴에 대한 사전 경고와 대안 제시

## 6. 확인 사항

- `.cursorrules` 파일 생성 완료
- C++ 기준 변환 완료
- 보고서 파일 생성 완료

