# MagicSquare ECB 아키텍처 규칙 생성 보고서

## 1. 작업 개요

- 작업 일자: 2026-05-18
- 대상 경로: `.cursor/rules/magicsquare-ecb-architecture.mdc`
- 목적: MagicSquare C++ 프로젝트에서 Cursor 에이전트가 ECB(Entity-Control-Boundary) 아키텍처 경계를 일관되게 따르도록 프로젝트 규칙 파일을 생성한다.

## 2. 생성 결과

루트 경로에 `.cursor` 폴더를 만들고, 그 안에 `rules` 폴더를 생성했다. 이후 Cursor 프로젝트 규칙 형식에 맞춰 `magicsquare-ecb-architecture.mdc` 파일을 작성했다.

생성된 규칙 파일은 다음 frontmatter를 가진다.

```yaml
---
description: ECB 3레이어 정의·의존성 방향·C++ 권장 폴더 트리
alwaysApply: true
---
```

`alwaysApply: true`로 설정했기 때문에 이 규칙은 MagicSquare 프로젝트 작업 전반에 항상 적용된다.

## 3. C++ 기준 변환 내용

사용자가 제공한 원본 규칙은 Python 프로젝트 구조를 기준으로 작성되어 있었다. 이번 작업에서는 ECB 정책의 의미는 유지하되 C++ 프로젝트에 맞게 다음 내용을 변환했다.

- 규칙 제목을 `ECB 아키텍처 (MagicSquare C++)`로 변경
- Python 패키지 구조인 `src/magicsquare/` 중심 예시를 C++의 `include/magicsquare/`와 `src/` 구조로 분리
- Python 전용 파일인 `__init__.py`와 `conftest.py`를 제거
- C++ 테스트 진입점 예시로 `tests/test_main.cpp`를 사용
- C++ 헤더 include 방향과 순환 include 방지 규칙을 추가
- 인터페이스, 추상 클래스, DTO, 의존성 주입을 통한 boundary 의존 역전 원칙을 명시

## 4. 레이어 정의

### Boundary

Boundary는 외부 입출력 계층이다. 콘솔, 웹, 데스크톱 UI, HTTP/gRPC API, CLI 등 외부와 직접 맞닿는 코드를 포함한다.

이 계층에서는 도메인 규칙이나 유스케이스 분기를 직접 구현하지 않고, 입력 변환과 출력 어댑트 후 control/entity로 처리를 위임해야 한다.

### Control

Control은 비즈니스 로직과 유스케이스 흐름을 조합하는 계층이다. 인터랙터, 유스케이스 클래스, 애플리케이션 서비스, 트랜잭션 경계, 검증, 워크플로 조합을 담당한다.

Control은 도메인 계층인 `entity`에만 의존해야 하며, boundary의 UI/API 구체 구현에 직접 의존하지 않는다.

### Entity

Entity는 도메인 데이터, 불변식, 순수 도메인 규칙을 담는 계층이다. 엔티티, 값 객체, 도메인 서비스, 순수 함수를 포함한다.

Entity는 다른 ECB 레이어에 의존하지 않아야 하며, 가장 안쪽의 안정적인 도메인 중심으로 유지한다.

## 5. 의존성 방향

규칙 파일에는 다음 의존성 방향을 명시했다.

- 허용: `boundary -> control -> entity`
- 허용: `control -> entity`
- 금지: `entity`가 `control` 또는 `boundary`에 의존
- 금지: `control`이 boundary의 구체 UI/API 어댑터에 직접 의존
- 금지: boundary 구현이 control/entity 내부 구현 세부사항에 과도하게 결합

의존성 역전이 필요한 경우 `control`은 인터페이스, 추상 클래스, DTO, 의존성 주입을 통해 boundary 구현 의존을 피하도록 했다.

## 6. C++ 적용 규칙

이번 규칙에는 C++ 프로젝트에서 ECB 경계를 지키기 위한 구체 규칙을 추가했다.

- public 헤더는 `include/magicsquare/` 아래에서 ECB 레이어별로 분리한다.
- 구현 파일은 `src/` 아래에서 동일한 ECB 레이어 구조를 따른다.
- `entity` 헤더는 `control` 또는 `boundary` 헤더를 include하지 않는다.
- `control` 헤더는 boundary 구체 타입을 include하지 않는다.
- boundary는 외부 입출력 변환만 담당하고 도메인 판단은 control/entity로 위임한다.
- 순환 include가 발생하면 전방 선언, 인터페이스 분리, 책임 이동을 우선 검토한다.

## 7. 권장 디렉터리 구조

규칙 파일에는 다음 C++ 기준 개념 트리를 제시했다.

```text
include/magicsquare/
├── boundary/
│   ├── api/
│   ├── cli/
│   └── ui/
├── control/
│   └── use_cases/
└── entity/
    ├── models/
    └── services/

src/
├── boundary/
│   ├── api/
│   ├── cli/
│   └── ui/
├── control/
│   └── use_cases/
└── entity/
    ├── models/
    └── services/

tests/
├── boundary/
├── control/
├── entity/
└── test_main.cpp
```

실제 루트 네임스페이스와 디렉터리 이름은 저장소에 맞게 조정할 수 있지만, ECB 3분할과 `tests/` 미러 구조는 유지하도록 했다.

## 8. 기대 효과

이번 규칙 파일 생성으로 Cursor 에이전트는 MagicSquare 프로젝트에서 다음 기준을 지속적으로 참조할 수 있다.

- ECB 레이어별 책임 분리
- 도메인 방향 의존성 유지
- C++ 헤더와 구현 파일의 계층별 배치
- 순환 include와 boundary 구체 타입 의존 방지
- 테스트 디렉터리의 ECB 미러 구조 유지

## 9. 확인 사항

- `.cursor` 폴더 생성 완료
- `.cursor/rules` 폴더 생성 완료
- `magicsquare-ecb-architecture.mdc` 파일 생성 완료
- C++ 기준 규칙 변환 완료
- 보고서 파일 생성 완료

