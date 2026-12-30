# issue-draft — NEW candidate: C++11: protected member access through a static_cast<Base&> object is accepted ([class.protected] violation)

**Title**: C++11: protected member access through a static_cast<Base&> object is accepted ([class.protected] violation)

**Version**: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8  **Flags**: `-std=c++11 -O0` (FTLC_NOCACHE=1)

### Summary
Page `io/basic istream/operator=`. [class.protected] access through a base-typed object is accepted

### Minimal repro (`repro_min.cpp`)
```cpp
// [class.protected] 11.4/1: a protected member may only be accessed through an object of the
// derived class (or a class derived from it), not through a base-typed glvalue.
// gcc/clang reject; ftlc accepts.
#include <sstream>
#include <cstdio>
struct D : std::iostream {
    D() : std::iostream(0) {}
    void assign(std::iostream&& o) { static_cast<std::iostream&>(*this) = std::move(o); }
};
int main() {
    std::stringstream a;
    D d;
    d.assign(std::move(a));
    std::printf("ok=%d\n", (int)d.good());
    return 0;
}
```

### Actual vs expected (-std=c++11 -O0)
| compiler | compile rc | run rc | output |
|---|---|---|---|
| gcc 16.2.0 | 1 | None | '' |
| clang 23.1.7 (gcc 16 headers) | 1 | None | '' |
| **ftlc 0.5.5** | 0 | 0 | 'ok=1\n' |
| ftlc stderr[0] | - | | |

### Standard reference
- C++11 [class.protected]/1 (N3337 11.4/1); cppreference io/basic_istream/operator= (protected member)
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_istream/operator=.html`; ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/`.

### Dedup
protected -> 9 hits, only #54 (alias template, unrelated) and #1516 (embedded-library access check skipped, related family, different face: here [class.protected] object-restriction on a base-typed glvalue, also reproduces with a user class). static_cast protected -> 0. protected member static_cast -> 0.

> 同候选（同一缺陷面）：本目录自留一份 canonical 副本，与 lib-070/10-io-basic-istream-operator=/issue-draft.md 一致；iostream 版最小复现见本目录 repro_min.cpp。
