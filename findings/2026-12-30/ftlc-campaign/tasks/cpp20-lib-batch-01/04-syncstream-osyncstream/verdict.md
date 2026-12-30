# 04-syncstream-osyncstream — 支持

**Feature**: Synchronized buffered (std::basic_osyncstream) (FTM)* — P0053R7
**Why introduced**: P0053R7 adds std::basic_osyncstream (and the <syncstream> header) so a thread can accumulate output in a private buffer and emit it atomically to the final stream.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_osyncstream.html

## 穿透性用例
- `case.cpp`: osyncstream over an ostringstream; `emit()` flushes the pending text, the remainder is flushed on destruction; ordering of the two emits verified byte-for-byte.
- (probe on the fly) default-constructed osyncstream is ill-formed: all three reject it.

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout (case.cpp, all three): `os=[hello 42 then] | after_emit=[hello 42 thenA]`

**Verdict: 支持** — see result.txt for exact per-compiler stderr first line + md5s.
