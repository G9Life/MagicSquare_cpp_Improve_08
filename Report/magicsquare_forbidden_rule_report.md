# MagicSquare C++ 금지 패턴 규칙 생성 보고서

## 1. 작업 개요

- 작업 일자: 2026-05-18
- 대상 경로: `.cursor/rules/magicsquare-forbidden.mdc`
- 목적: MagicSquare C++ 프로젝트에서 Cursor 에이전트가 피해야 할 구현 패턴과 권장 대안을 항상 참조하도록 규칙 파일을 생성한다.

## 2. 생성 결과

`.cursor/rules` 경로에 `magicsquare-forbidden.mdc` 파일을 생성했다. 이 파일은 Cursor 프로젝트 규칙 형식에 맞춰 작성했으며, 프로젝트 전체에 항상 적용되도록 설정했다.

생성된 규칙 파일의 frontmatter는 다음과 같다.

```yaml
---
description: C++ 금지 패턴(std::cout, 하드코딩, catch-all 등)과 대안
alwaysApply: true
---
```

`alwaysApply: true` 설정으로 인해 MagicSquare 프로젝트의 모든 작업에서 해당 금지 패턴 규칙이 적용된다.

## 3. C++ 기준 변환 내용

사용자가 제공한 원본 규칙은 Python 프로젝트의 금지 패턴을 기준으로 작성되어 있었다. 이번 작업에서는 규칙의 목적은 유지하되 C++ 개발 문맥에 맞게 다음 항목을 변환했다.

- Python의 `print()` 금지를 C++의 `std::cout`/`std::cerr` 디버깅 출력 금지로 변경
- Python의 bare `except` 금지를 C++의 `catch(...)` 및 광범위 예외 처리 남용 금지로 변경
- Python 타입 힌트 규칙을 C++ public API의 명시적 타입 사용 규칙으로 변경
- C++에서 중요한 소유권·수명 문제를 반영해 raw pointer 남용 금지 항목 추가
- ECB 아키텍처 위반 항목은 C++ boundary/control/entity 의존성 기준으로 유지

## 4. 금지 패턴 요약

### 4.1 디버깅용 출력 잔존

프로덕션 경로에 디버깅 목적으로 작성한 `std::cout` 또는 `std::cerr`를 남기는 것을 금지했다.

이유는 로그 레벨 관리, 관측 가능성, 출력 혼잡, 테스트 안정성에 악영향을 주기 때문이다. 대안으로는 프로젝트 logging 모듈, structured logger, boundary의 명시적 출력 어댑터 사용을 제시했다.

### 4.2 매직 넘버·문자열 하드코딩

의미 없는 숫자와 문자열을 코드에 직접 하드코딩하는 것을 금지했다.

이유는 변경과 검증이 어렵고 의도 파악이 힘들며 중복이 발생하기 쉽기 때문이다. 대안으로는 `entity`의 이름 있는 `constexpr` 상수, `enum class`, 설정 객체, 파라미터화된 팩토리를 제시했다.

### 4.3 광범위 예외 처리 남용

`catch(...)` 또는 지나치게 넓은 예외 처리를 남용하는 것을 금지했다.

이유는 예상하지 못한 오류를 삼키고, 원인 추적과 실패 재현을 어렵게 만들기 때문이다. 대안으로는 구체 예외 타입을 처리하고, 필요한 경우 로깅 후 재던지거나 boundary에서만 사용자 메시지와 에러 코드로 변환하는 방식을 제시했다.

### 4.4 public API 타입 추론 남용

public 함수와 메서드에서 불명확한 타입 추론을 남용하는 것을 금지했다.

이유는 API 계약이 흐려지고 정적 분석 일관성이 깨지기 때문이다. 대안으로는 public API의 파라미터와 반환 타입을 명시하고, `auto` 반환 타입은 의도가 명확한 제한된 경우에만 사용하는 방식을 제시했다.

### 4.5 raw pointer 남용

소유권과 수명 규칙이 불분명한 raw pointer 사용을 금지했다.

이유는 메모리 누수, dangling pointer, 이중 해제와 같은 수명 오류를 만들기 쉽기 때문이다. 대안으로는 값 타입, 참조, `std::unique_ptr`, `std::shared_ptr`, `std::span` 등 의도를 드러내는 타입 사용을 제시했다.

### 4.6 ECB 의존성 위반

`entity` 또는 `control`이 boundary의 구체 프레임워크에 직접 의존하는 구조를 금지했다.

이유는 ECB 의존성 방향을 위반하고, 도메인 코드가 UI/API/CLI 구현 세부사항에 묶이기 때문이다. 대안으로는 인터페이스, DTO, 의존성 주입을 통해 boundary에서 어댑트하는 방식을 제시했다.

## 5. 기대 효과

이번 규칙 파일 생성으로 Cursor 에이전트는 MagicSquare C++ 프로젝트에서 다음 위험을 사전에 줄일 수 있다.

- 프로덕션 코드에 남는 임시 디버깅 출력
- 의미가 드러나지 않는 하드코딩 값
- 오류를 숨기는 광범위 예외 처리
- public API 계약을 흐리는 타입 추론
- 소유권과 수명이 불명확한 포인터 사용
- ECB 계층 간 잘못된 의존성

## 6. 확인 사항

- `magicsquare-forbidden.mdc` 파일 생성 완료
- Python 금지 패턴을 C++ 기준으로 변환 완료
- `alwaysApply: true` 설정 완료
- 보고서 파일 생성 완료

