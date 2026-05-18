# MagicSquare C++ TDD·테스트 규칙 생성 보고서

## 1. 작업 개요

- 작업 일자: 2026-05-18
- 대상 경로: `.cursor/rules/magicsquare-tdd-testing.mdc`
- 목적: MagicSquare C++ 프로젝트에서 Cursor 에이전트가 TDD Red-Green-Refactor 흐름과 C++ 테스트 작성 기준을 일관되게 따르도록 규칙 파일을 생성한다.

## 2. 생성 결과

`.cursor/rules` 경로에 `magicsquare-tdd-testing.mdc` 파일을 생성했다. 이 규칙은 C++ 소스와 헤더 파일 작업 시 적용되며, TDD 단계별 규칙과 테스트 작성 기준을 함께 정의한다.

생성된 규칙 파일의 frontmatter는 다음과 같다.

```yaml
---
description: C++ TDD Red-Green-Refactor 및 GoogleTest/Catch2·AAA·fixture 규칙
globs: "**/*.{cpp,cc,cxx,h,hpp,hxx}"
alwaysApply: false
---
```

`alwaysApply: false`로 설정되어 있으며, C++ 소스·헤더 파일을 다룰 때 적용된다.

## 3. C++ 기준 변환 내용

사용자가 제공한 원본 규칙은 Python의 pytest와 fixture 스코프를 기준으로 작성되어 있었다. 이번 작업에서는 같은 TDD 원칙을 유지하면서 C++ 프로젝트에 맞게 다음과 같이 변환했다.

- pytest 기준을 GoogleTest, Catch2 등 저장소에서 채택한 C++ 테스트 프레임워크 기준으로 변경
- 테스트 실행 방식을 CTest 또는 저장소에서 정의한 테스트 명령 기준으로 변경
- Python의 `test_` 접두사 규칙을 C++의 `*_test.cpp` 또는 `*_tests.cpp` 접미사 규칙으로 변경
- pytest marker를 CTest label, GoogleTest filter, Catch2 tag 기준으로 변경
- pytest fixture scope를 GoogleTest fixture, Catch2 `TEST_CASE`, RAII, 테스트 케이스별 독립 상태 기준으로 변경
- ECB 레이어별 테스트 작성 기준을 추가

## 4. TDD 단계별 규칙

### 4.1 Red

Red 단계에서는 실패하는 테스트를 먼저 작성하고, 의도한 실패를 확인한 뒤 구현으로 넘어가도록 했다.

테스트는 요구사항을 행동과 경계값 중심으로 번역해야 하며, 컴파일과 실행은 가능해야 한다. 단, 결과는 의도대로 실패해야 한다. 한 번에 하나의 작은 동작만 다루도록 제한했다.

금지 사항은 프로덕션 코드를 먼저 작성해 테스트를 통과시키는 것과 실패 원인을 확인하지 않은 채 다음 단계로 넘어가는 것이다.

### 4.2 Green

Green 단계에서는 테스트를 통과시키는 데 필요한 최소 코드만 작성하도록 했다.

단순 구현이나 상수 반환은 허용하지만, 다음 Red에서 드러날 거짓 통과는 피해야 한다. 모든 테스트가 Green이 될 때까지 작은 단위로 반복하도록 했다.

이 단계에서는 구조 개선, 이름 변경, 중복 제거와 같은 리팩터링을 하지 않으며 범위 밖 기능도 추가하지 않는다.

### 4.3 Refactor

Refactor 단계에서는 외부에서 관찰 가능한 동작을 유지한 채 설계와 가독성을 개선하도록 했다.

테스트 스위트는 계속 Green 상태를 유지해야 하며, 커버리지는 80% 미만으로 떨어지지 않아야 한다. ECB 경계에 맞게 책임 이동, 이름 정리, 중복 제거를 수행할 수 있다.

새 기능이나 새 공개 동작을 추가하거나 테스트를 약화·삭제해 Green만 맞추는 방식은 금지했다.

## 5. 테스트 작성 기준

### 5.1 프레임워크와 실행

테스트 프레임워크는 GoogleTest, Catch2 등 저장소에서 채택한 C++ 테스트 프레임워크를 따르도록 했다. 테스트 실행은 CTest 또는 저장소에서 정의한 테스트 실행 명령을 기준으로 한다.

작성 패턴은 AAA(Arrange-Act-Assert)를 따른다. 커버리지는 최소 80%를 기준으로 한다.

### 5.2 이름과 선택 실행

테스트 파일명은 `*_test.cpp` 또는 `*_tests.cpp` 접미사를 사용하도록 했다.

느린 테스트와 통합 테스트는 CTest label, GoogleTest filter, Catch2 tag 등을 사용해 선택 실행 가능하게 구분하도록 했다.

### 5.3 Fixture와 수명 관리

기본 원칙은 테스트 케이스별 독립 상태 유지이다.

GoogleTest에서는 `SetUp()`/`TearDown()` 또는 fixture 클래스를 사용할 수 있으나, 테스트 간 변경 가능한 상태를 공유하지 않아야 한다. Catch2에서는 `TEST_CASE` 단위 격리를 기본으로 하고 필요한 경우 fixture 또는 section을 명확히 분리한다.

비용이 큰 읽기 전용 리소스만 suite/module 수준 공유를 검토할 수 있으며, 상태 누수가 없어야 한다. 변경 가능한 전역 상태와 테스트 순서 의존은 금지했다. 외부 리소스 정리는 RAII를 우선 사용한다.

## 6. ECB 레이어별 테스트 기준

규칙 파일에는 ECB 계층별 테스트 작성 기준도 포함했다.

- Entity 테스트는 외부 입출력 없이 순수 도메인 동작을 검증한다.
- Control 테스트는 유스케이스 흐름과 entity 협력을 검증하되 boundary 구현체에 결합하지 않는다.
- Boundary 테스트는 입출력 변환과 어댑터 동작을 검증하고 도메인 규칙 중복 구현을 피한다.

## 7. 기대 효과

이번 규칙 파일 생성으로 Cursor 에이전트는 MagicSquare C++ 프로젝트에서 다음 기준을 일관되게 적용할 수 있다.

- TDD Red-Green-Refactor 단계별 작업 범위 유지
- 테스트 우선 개발 흐름 준수
- C++ 테스트 프레임워크와 실행 명령 존중
- AAA 패턴 기반 테스트 작성
- 테스트 격리와 fixture 수명 관리
- ECB 레이어별 테스트 책임 분리

## 8. 확인 사항

- `magicsquare-tdd-testing.mdc` 파일 생성 완료
- pytest/fixture 규칙을 C++ 기준으로 변환 완료
- C++ 소스·헤더 대상 `globs` 설정 완료
- 보고서 파일 생성 완료

