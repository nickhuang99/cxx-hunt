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
