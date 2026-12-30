# issue-draft: std::vprint_nonunicode_buffered is not declared in ftlc <print>

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Standard**: C++23 [print.fun] (P2093R14 / P2539R4); cppreference `cpp/io/vprint_nonunicode`:

```
void vprint_nonunicode( std::FILE* stream, std::string_view fmt, std::format_args args );            // (1)
void vprint_nonunicode_buffered( std::FILE* stream, std::string_view fmt, std::format_args args );   // (2)
void vprint_nonunicode_buffered( std::string_view fmt, std::format_args args );                      // (3)
```

## Repro (`repro_min.cpp`)
```cpp
#include <print>
#include <cstdio>
int main(){
  int x = 7;
  auto a = std::make_format_args(x);
  std::vprint_nonunicode_buffered(stdout, "{}\n", a);
  std::fflush(stdout);
}
```
## Expected vs actual
- gcc 16.2.0: cc=0, run=0, prints `7`
- clang 23.1.7 (libstdc++ 16.2.0 headers): cc=0, run=0, prints `7`
- ftlc 0.5.5: cc=1, `error: use of undeclared identifier 'vprint_nonunicode_buffered'`

## Evidence in ftlc source (`/tmp/rysana-os-ftlc-04df8fc/src/rt/prelude/format.hpp`)
lines 983-986 declare only the non-buffered forms + two `string_view`-only overloads;
no `_buffered` overload exists.

## Dedup (GitHub search API, 2026-12-30)
- `repo:rysana-os/ftlc vprint_nonunicode_buffered` -> total_count 0
- `repo:rysana-os/ftlc vprint` -> only #788 (write-failure issue), different.
