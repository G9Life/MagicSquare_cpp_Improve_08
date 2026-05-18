# MagicSquare C++ 코드 스타일 규칙 생성 보고서

## 1. 작업 개요

- 작업 일자: 2026-05-18
- 대상 경로: `.cursor/rules/magicsquare-cpp-code-style.mdc`
- 목적: MagicSquare C++ 프로젝트에서 Cursor 에이전트가 C++ 소스와 헤더 파일을 수정할 때 적용할 코드 스타일 기준을 정의한다.

## 2. 생성 결과

`.cursor/rules` 경로에 `magicsquare-cpp-code-style.mdc` 파일을 생성했다. 이 규칙은 C++ 파일에만 적용되도록 `globs`를 설정했으며, C++ 표준, 포매터, 타입 사용, 문서화, include 순서, 헤더 작성, 오류 처리 기준을 포함한다.

생성된 규칙 파일의 frontmatter는 다음과 같다.

```yaml
---
description: C++ 스타일(표준, clang-format, 명시적 타입, Doxygen 주석)
globs: "**/*.{cpp,cc,cxx,h,hpp,hxx}"
alwaysApply: false
---
```

`alwaysApply: false`로 설정했기 때문에 이 규칙은 C++ 소스·헤더 파일을 다룰 때 적용된다.

## 3. C++ 기준 변환 내용

사용자가 제공한 원본 규칙은 Python 코드 스타일을 기준으로 작성되어 있었다. 이번 작업에서는 MagicSquare C++ 프로젝트에 맞춰 다음과 같이 변환했다.

- Python 3.11 기준을 C++17 이상 기준으로 변경
- PEP8 기준을 C++ Core Guidelines 및 저장소 로컬 스타일 기준으로 변경
- Black 88열 기준을 `.clang-format` 우선의 100열 기준으로 변경
- Python 타입 힌트 규칙을 public API의 명시적 파라미터·반환 타입 규칙으로 변경
- Google docstring 규칙을 public 클래스·함수·메서드의 간결한 주석 또는 Doxygen 스타일 문서화 기준으로 변경
- Python import 순서를 C++ include 순서 기준으로 변경
- C++ 특성에 맞춰 헤더 작성, 소유권, 수명, 오류 처리 기준을 추가

## 4. 주요 코드 스타일 기준

### 4.1 C++ 표준과 포매팅

규칙 파일은 C++17 이상을 기준으로 한다. 스타일은 C++ Core Guidelines와 저장소 로컬 스타일을 따르며, 포매터는 `clang-format`을 사용한다.

최대 줄 길이는 100열을 기본으로 하되, 저장소에 `.clang-format` 설정이 있으면 해당 설정을 우선 적용하도록 했다.

### 4.2 타입과 API 계약

public API의 파라미터와 반환 타입은 명시적으로 작성하도록 했다. 불명확한 `auto` 반환 타입은 금지하고, 지역 변수의 `auto`는 타입이 우변에서 명확하거나 반복자처럼 가독성이 좋아지는 경우에만 허용했다.

소유권이 있는 포인터는 `std::unique_ptr` 또는 `std::shared_ptr`로 표현하고, 소유권이 없는 참조는 참조, raw pointer, `std::span`, `std::string_view` 등 의도가 드러나는 타입을 선택하도록 했다.

### 4.3 헤더 작성

헤더는 필요한 최소 include만 포함하고, 가능한 경우 전방 선언을 사용하도록 했다. 구현 세부사항은 헤더에 노출하지 않으며, include guard 또는 `#pragma once`를 사용한다.

또한 ECB 레이어 경계를 넘는 include를 만들지 않도록 명시했다.

### 4.4 네이밍과 상수

클래스와 struct 이름은 저장소 기존 스타일을 우선하도록 했다. 상수는 의미가 드러나는 이름을 사용하고, 매직 넘버는 `constexpr`, `enum class`, 설정 객체로 대체하도록 했다.

함수 이름은 동작을 드러내는 동사 또는 동사구를 사용하도록 했다.

### 4.5 오류 처리

예외를 사용할 경우 구체 예외 타입을 처리하도록 했다. `catch(...)`는 boundary 또는 최상위 오류 변환 지점처럼 의도가 명확한 곳으로 제한했다.

프로젝트가 실패를 값으로 표현하는 방식을 사용한다면 `std::optional`, `std::variant`, `expected` 계열 타입 등 저장소 관례를 따르도록 했다.

## 5. 기대 효과

이번 규칙 파일 생성으로 Cursor 에이전트는 C++ 파일 작업 시 다음 기준을 일관되게 적용할 수 있다.

- C++17 이상 기준 유지
- `clang-format` 기반 포매팅 적용
- public API의 명확한 타입 계약 유지
- include 순서와 순환 include 방지
- 헤더의 구현 세부사항 노출 방지
- 소유권과 수명 표현 명확화
- 구체 예외 타입 중심의 오류 처리

## 6. 확인 사항

- `magicsquare-cpp-code-style.mdc` 파일 생성 완료
- Python 코드 스타일 규칙을 C++ 기준으로 변환 완료
- C++ 소스·헤더 대상 `globs` 설정 완료
- 보고서 파일 생성 완료

