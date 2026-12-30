# issue-draft — C++20 vformat: overflowing argument index `"{18446744073709551616}"` is accepted (same defect as OPEN #1043)

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Summary

[format.string.general]/2: an arg-id must refer to an existing argument; [format.err.report]/1:
an invalid format string must raise `std::format_error`. The arg-id
`18446744073709551616` (= 2^64) overflows and must therefore be rejected with `format_error`.

gcc 16.2.0 and clang 23.1.7 both throw `std::format_error` (our probe prints `rejected`).
ftlc accepts it and formats `[7]`, because the index is accumulated in a signed `long` without
an overflow check and wraps back to a small in-range index.

## Reproduction (`repro_min.cpp`)

```cpp
#include <format>
#include <cstdio>
int main() {
  int v = 7;
  try { std::string r = std::vformat("{18446744073709551616}", std::make_format_args(v)); printf("accepted [%s]\n", r.c_str()); }
  catch (const std::format_error&) { printf("rejected\n"); }
  return 0;
}
```

## Observed

| Compiler | compile rc | run rc | output |
|---|---|---|---|
| ftlc 0.5.5 | 0 | 0 | `accepted [7]` |
| gcc 16.2.0 | 0 | 0 | `rejected` |
| clang 23.1.7 (libstdc++ 16.2 headers) | 0 | 0 | `rejected` |

## Standard basis

- [format.string.general]/2, [format.err.report]/1 (ISO C++20), cppreference local mirror
  `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/vformat.html`,
  ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/format.string.general.html`.

## Suspected source

`src/rt/prelude/format.hpp:853` (`while (p != e && *p >= '0' && *p <= '9') idx = (idx < 0 ? 0 : idx * 10) + (*p++ - '0');`) and the nested-width loop at :884 — no overflow guard.

## Dedup / relation to open issues

`dedup-search.txt`: exact match with **OPEN #1043** ("C++23: vformat accepts overflowing
argument indices ...", first table row). Same defect; this run re-measured it under
`-std=c++20 -O0` with gcc 16.2.0 / clang 23.1.7. **Do not open a new issue** — suggest
commenting on #1043 that it also reproduces at `-std=c++20`.

<!-- ftlc-conformance-055-cpp20lib-b05:12 -->
