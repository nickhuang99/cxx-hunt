# issue-draft: std::vprint_unicode_buffered / std::vprint_nonunicode_buffered are not declared in ftlc <print>

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Standard**: C++23 [print.fun] (P2093R14 / P2539R4); cppreference `cpp/io/vprint_unicode`: 

```
void vprint_unicode( std::FILE* stream, std::string_view fmt, std::format_args args );            // (1)
void vprint_unicode_buffered( std::FILE* stream, std::string_view fmt, std::format_args args );   // (2)
void vprint_unicode_buffered( std::string_view fmt, std::format_args args );                      // (3)
```

## Repro (`repro_min.cpp`)
```cpp
#include <print>
#include <cstdio>
int main(){
  int x = 7;
  auto a = std::make_format_args(x);
  std::vprint_unicode_buffered(stdout, "{}\n", a);
  std::fflush(stdout);
}
```
## Expected vs actual
- gcc 16.2.0: cc=0, run=0, prints `7`
- clang 23.1.7 (libstdc++ 16.2.0 headers): cc=0, run=0, prints `7`
- ftlc 0.5.5: cc=1, `error: use of undeclared identifier 'vprint_unicode_buffered'`

## Evidence in ftlc source (`/tmp/rysana-os-ftlc-04df8fc/src/rt/prelude/format.hpp`)
lines 983-986 declare only the non-buffered forms + two `string_view`-only overloads:
```
inline void vprint_unicode(FILE* fp, string_view fmt, const format_args& args) { ... }
inline void vprint_nonunicode(FILE* fp, string_view fmt, const format_args& args) { ... }
inline void vprint_unicode(string_view fmt, const format_args& args) { ... }
inline void vprint_nonunicode(string_view fmt, const format_args& args) { ... }
```
No `_buffered` overloads at all — the C++23 `<print>` surface is incomplete.
Note: `__cpp_lib_print` is 202207L in ftlc vs 202406L in gcc/clang — the macro-value part is known #701;
this issue is the MISSING FUNCTIONS (compile error), a separate defect.

## Dedup (GitHub search API, 2026-12-30)
- `repo:rysana-os/ftlc vprint_unicode_buffered` -> total_count 0
- `repo:rysana-os/ftlc vprint_nonunicode_buffered` -> total_count 0
- `repo:rysana-os/ftlc vprint` -> #788 (`std::print`/`std::println` stdout overloads silently ignore write failures) — different issue
