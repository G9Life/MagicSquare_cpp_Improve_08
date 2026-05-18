# MagicSquare 프로젝트 규칙 생성 보고서

## 1. 작업 개요

- 작업 일자: 2026-05-18
- 대상 경로: `.cursor/rules/magicsquare-project.mdc`
- 목적: MagicSquare C++ 프로젝트의 목표와 AI 에이전트의 코드 작성 전·중·후 행동 기준을 항상 적용되는 Cursor 규칙으로 정의한다.

## 2. 생성 결과

`.cursor/rules` 경로에 `magicsquare-project.mdc` 파일을 생성했다. 이 규칙은 프로젝트 목표, 코딩 전 점검, 코딩 중 준수 사항, 코딩 후 검증, 위반 시 응답 방식을 포함한다.

생성된 규칙 파일의 frontmatter는 다음과 같다.

```yaml
---
description: MagicSquare C++ 프로젝트 목표와 AI 에이전트 행동(전·중·후)
alwaysApply: true
---
```

`alwaysApply: true`로 설정되어 MagicSquare 프로젝트의 모든 작업에서 기본 정책으로 적용된다.

## 3. C++ 기준 변환 내용

사용자가 제공한 원본 규칙은 Python 프로젝트 기준이었다. 이번 작업에서는 동일한 정책 의도를 유지하면서 C++ 프로젝트에 맞게 다음 항목을 변환했다.

- 언어를 `Python`에서 `C++`로 변경
- pytest 기반 테스트 기준을 GoogleTest, Catch2, CTest 등 C++ 테스트 체계 기준으로 변경
- 타입 힌트 규칙을 public API의 명시적 파라미터·반환 타입 규칙으로 변경
- PEP8과 88열 기준을 `.clang-format` 또는 프로젝트 로컬 C++ 스타일 준수 기준으로 변경
- Python import 경계 규칙을 C++ include 및 계층 의존성 규칙으로 변경
- public 헤더(`include/`)와 구현 파일(`src/`)의 책임 위치 결정 절차를 추가
- 소유권과 수명 표현을 값 타입, 참조, 스마트 포인터로 명확히 하도록 추가

## 4. 프로젝트 목표

규칙 파일에서는 MagicSquare 프로젝트를 다음과 같이 정의했다.

- 이름: MagicSquare
- 언어: C++
- 요약: 마방진 도메인을 ECB(Entity-Control-Boundary)로 분리하고, 듀얼 트랙 TDD로 요구사항·설계·구현을 정렬한다.

주요 목표는 ECB 3레이어에 맞는 모듈 경계를 유지하고, 저장소에서 채택한 C++ 테스트 체계와 최소 커버리지 기준을 충족하며, 명시적 타입·public API 문서화·clang-format 기준을 일관되게 적용하는 것이다.

## 5. AI 에이전트 행동 기준

### 5.1 코드 작성 전

AI 에이전트는 코드를 작성하기 전에 `tests/` 및 동일 ECB 영역의 관련 테스트 파일을 먼저 확인해야 한다. 기존 케이스, fixture, 태그 또는 라벨을 파악한 뒤 ECB 의존성 방향과 권장 디렉터리 트리를 위반하지 않는 계획을 세워야 한다.

또한 C++ 프로젝트 특성을 반영해 public 헤더(`include/`)와 구현 파일(`src/`)의 책임 위치를 먼저 결정하도록 했다.

### 5.2 코드 작성 중

코드 작성 중에는 ECB 레이어 경계를 넘는 include와 직접 호출을 만들지 않아야 한다. 특히 `entity`가 `control` 또는 `boundary`를 include하지 않고, `control`이 boundary의 구체 UI/API/CLI 타입에 직접 의존하지 않도록 했다.

public API에는 의도가 드러나는 명시적 타입을 사용하고, 소유권과 수명은 값 타입, 참조, 스마트 포인터 등으로 표현해야 한다. 포매팅은 `.clang-format` 또는 프로젝트 로컬 C++ 스타일을 따른다.

TDD 관점에서는 현재 단계가 red, green, refactor 중 어디인지에 맞는 변경만 수행해야 한다.

### 5.3 코드 작성 후

코드 작성 후에는 저장소에서 정의한 테스트 명령과 커버리지 기준을 확인해야 한다. 최소 커버리지 기준은 80%로 유지했다.

또한 새 금지 패턴이 생기지 않았는지, 새 include가 순환 include 또는 불필요한 계층 의존성을 만들지 않았는지 점검하도록 했다.

## 6. 위반 시 응답 방식

규칙 위반이 있을 경우 AI 에이전트는 응답 맨 앞에 짧은 경고 블록을 둬야 한다.

대상 위반 항목은 다음과 같다.

- `tdd_rules`
- ECB 아키텍처
- 금지 패턴
- 코드 스타일

예시는 다음과 같이 C++ 규칙 파일에 반영했다.

```text
[경고] green_phase: 리팩터링 시도 감지 - 중단 후 테스트만 유지할 것
```

## 7. 기대 효과

이번 규칙 파일 생성으로 Cursor 에이전트는 MagicSquare C++ 프로젝트에서 다음 기준을 지속적으로 따를 수 있다.

- 작업 전 테스트와 ECB 영역 확인
- 작업 중 계층 경계와 include 방향 유지
- public API의 명시적 타입 사용
- C++ 소유권과 수명 표현의 명확화
- TDD 단계별 변경 범위 유지
- 작업 후 테스트, 커버리지, 금지 패턴 점검

## 8. 확인 사항

- `magicsquare-project.mdc` 파일 생성 완료
- Python 기준 내용을 C++ 기준으로 변환 완료
- `alwaysApply: true` 설정 완료
- 보고서 파일 생성 완료

