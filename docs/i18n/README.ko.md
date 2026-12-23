# UPL+ v3.0.0 — 시스템 프로그래밍 언어 및 폴리글랏 컴파일러

UPL+는 13개의 자연어 어휘 방언과 20개 이상의 소스 언어를 GC와 외부 의존성 없는 네이티브 ANSI C99로 컴파일합니다.

## 주요 기능

- 13개 자연어를 지원하는 UTF-8 렉서
- 엄격한 의미 분석(`upl_sema.c`) 및 `#line` 디버그 매핑
- C/C++ 헤더 생성(`--emit-header`) 및 LSP 서버(`upl_lsp.exe`)
- 의존성 없는 23개 표준 모듈 및 26/26 SHA-256 검증(`upl_pm`)
- VS Code / Antigravity 확장(`upl-lang-3.1.0.vsix`)

## 빠른 시작

```bash
uplc new my_app
uplc check my_app/src/main.upl
uplc run my_app/src/main.upl
uplc --emit-c my_app/src/main.upl
uplc --emit-header my_app/src/main.upl -o module.h
```

## 검증 결과

`8/8` 테스트 통과(`0` 실패), `NeuroOS-Pure-UPL` `41/41` 검증 완료, `200`개 `.upl` 감사에서 멈춤 `0`건.

---
Full manual: [`../MANUAL_UPL_COMPLETO.md`](../MANUAL_UPL_COMPLETO.md) | Language switcher: [`INDEX.md`](INDEX.md)
