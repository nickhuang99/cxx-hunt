**Version** (`ftlc --version`):

ftlc 0.5.5 (x64-linux) — binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7 (master 04df8fc)

**Command:**

```
ftlc -std=c++23 -O0 min.cpp -o a.out
```

**Source** (as small as you can make it):

```cpp
%:include <iostream>
int main(){ std::cout << 1; }
```

**Expected:**

Accepted (per [lex.digraph]: `%:include` is the digraph spelling of `#include`). gcc 16.2.0 and clang 23.1.7 both accept and print `1`.

**Got:**

```
min.cpp:2:13: error: use of undeclared identifier 'cout'
  2 | int main(){ std::cout << 1; }
    |             ^^^
```

**Why this looks like a bug, not a documented difference**

- `%:include <cstdio>` (C header) works; `%:include <vector>`, `<string>`, `<cstdio>` compile.
- The failure is specific to headers served by FTLC's own library layer: `%:include <iostream>`, `<map>`, `<set>` fail with "undeclared identifier 'cout'/'map'/'set'".
- Suspect: the `%:include` token has `SufDigraph`, so a `#include` path that matches against the raw/interned header name (e.g. an included-header set used to supply the library's interop content, `header_gated_macros` / libimage "included" lookup in src/front/preprocess.cpp) misses, because the lookup stores a different spelling/name than the plain `#include` path.
- GCC/Clang accept; C++23 does not special-case this header.

**Root cause (source-read, 2026-12-30)**

`src/driver/main.cpp:1420-1427` `scan_text()` recognises preprocessor includes only via the byte `#`:

```cpp
q = Ftl::find_byte(q, b + to, '#', ':', '`')
if (*q == '#') {
    const char* d = q + 1;
    while (d < e && (*d == ' ' || *d == '\t')) ++d;
    if (usize(e - d) >= 7 && std::memcmp(d, "include", 7) == 0)
        r.includes.push_back(usize(d - 1 - b));
```

For `%:include <iostream>` the `%:` digraph is skipped by the `q[1] != ':'` test (`continue`), so the header
is never added to `prelude_selection` (`sel.headers`, main.cpp:1714-1720) and the library image is not loaded
with `iostream`'s declarations — hence `std::cout` is "undeclared".
The lexer (`src/front/lexer_raw.cpp:2344`) treats `#` and `%:` identically for directives, so the preprocessor
itself is fine; the mismatch is the pre-scan.
