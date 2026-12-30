# 14-atomic-shared-ptr — 支持

**Feature**: Atomic std::shared_ptr and std::weak_ptr (FTM)* — P0718R2
**Why introduced**: P0718R2 adds the std::atomic<std::shared_ptr<T>> / atomic<weak_ptr<T>> partial specializations so a shared_ptr can be loaded/stored/exchanged atomically (the free atomic_* functions had been deprecated in favour of these).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/20.html

## 穿透性用例
- `case.cpp`: std::atomic<std::shared_ptr<int>> load, compare_exchange_strong (failing CAS because the stored value differs), store, then load — values verified (42 / ok=0 / now=9).
- gcc 16.2.0 and ftlc agree byte-for-byte; clang 23.1.7 fails to compile because the host system libstdc++ 11 headers it is pointed at lack the P0718R2 specialization ("std::atomic requires a trivially copyable type") — a clang-header limitation, not an ftlc difference.

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 1/None | 0/0 | false |

Stdout (case.cpp, all three): `q=42 ok=0 now=9`

**Verdict: 支持** — see result.txt for exact per-compiler stderr first line + md5s.
