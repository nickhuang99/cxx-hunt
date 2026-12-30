# issue-draft · 03-flush_emit — ftlc calls buf->emit() from std::flush_emit even when the stream is not good (missing sentry)

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: run-time behaviour differs from ISO (rejects-valid? no — wrong output / unguarded emit)

## Minimal repro (`min_flush_emit_sentry.cpp`)
```cpp
#include <syncstream>
#include <sstream>
#include <ostream>
#include <iostream>
int main(){
  std::ostringstream out;
  std::osyncstream os(out);
  os << "abc";
  os.setstate(std::ios_base::badbit);   // stream is no longer good
  os << std::flush_emit;                // ISO [ostream.manip]/12: sentry fails -> buf->emit() NOT called
  std::cout << "out=[" << out.str() << "] rdstate=" << os.rdstate() << "\n";
}
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 min_flush_emit_sentry.cpp -o out`
(gcc 16.2.0: `g++ -std=c++20 -O0`; clang 23.1.7: `clang-23 -std=c++20 -O0 -isystem <gcc16 c++ include> -L.../lib64 -lstdc++`)

## Observed
| compiler | compile rc | run rc | stdout |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | `out=[] rdstate=5` |
| clang 23.1.7 | 0 | 0 | `out=[] rdstate=5` |
| ftlc 0.5.5 | 0 | 0 | `out=[abc] rdstate=5` |

## Expected (标准依据)
ISO C++20 [ostream.manip]/12 (local: /mnt/sda3/diabloforum/cxx-2026-12-02/ostream.manip.html ; cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/flush_emit.html):
> Calls `os.flush()`. Then, if `os.rdbuf()` is a `basic_syncbuf<...>*` called `buf`, behaves as an unformatted output function ([ostream.unformatted]) of `os`. After constructing a sentry object, calls `buf->emit()`. If that call returns false, calls `os.setstate(ios_base::badbit)`.

A failed sentry means `buf->emit()` must NOT be called, so the buffered `abc` stays in the syncbuf and `out` remains empty when `os` is destroyed while in badbit state. gcc and clang both print `out=[]`.

## Got
ftlc emits the buffer anyway: `out=[abc]`. In the ftlc prelude (`src/rt/prelude/streambuf.hpp:123`),
```cpp
template <class C, class Tr> basic_ostream<C, Tr>& flush_emit(basic_ostream<C, Tr>& os) {
  os.flush();
  if (auto* b = dynamic_cast<basic_syncbuf<C, Tr>*>(os.rdbuf()))
    if (!b->emit()) os.setstate(ios_base::badbit);
  return os;
}
```
— no sentry and no `os.good()` check. (Separately, the `dynamic_cast` to `basic_syncbuf<C,Tr>` misses the Allocator parameter — already reported as OPEN #827.)

## Dedup
See `dedup-search.txt`: local 1274-issue snapshot + live GitHub search — #827 (custom allocator) and #828 (failbit vs badbit) are related but NOT this defect. no duplicate found → candidate new issue.
