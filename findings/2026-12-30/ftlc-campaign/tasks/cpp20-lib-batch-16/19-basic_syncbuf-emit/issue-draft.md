# issue-draft · 19-basic_syncbuf-emit — ftlc basic_syncbuf::emit() discards the buffered output when the transfer fails

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: run-time data loss (rejects-valid? no — wrong behaviour)

## Minimal repro (`min_emit_loses_buffer.cpp`)
```cpp
#include <syncstream>
#include <iostream>
#include <streambuf>
#include <string>
struct Buf : std::streambuf {
  std::string got; bool fail = true;
  std::streamsize xsputn(const char* s, std::streamsize n) override {
    if (fail) return 0;
    got.append(s, (size_t)n); return n;
  }
  int overflow(int c) override { return c; }
  int sync() override { return 0; }
};
int main(){
  Buf b; std::syncbuf sb(&b);
  sb.sputn("abc",3);
  bool e1 = sb.emit();            // xputn returns 0 -> emit() returns false
  b.fail = false;
  bool e2 = sb.emit();            // retry after the wrapped buffer recovers
  std::cout << "e1=" << e1 << " e2=" << e2 << " got=[" << b.got << "]\n";
}
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 min_emit_loses_buffer.cpp -o out`
(gcc 16.2.0: `g++ -std=c++20 -O0`; clang 23.1.7: `clang-23 -std=c++20 -O0 -isystem <gcc16 c++ include> -L/mnt/sda1/gccdev/install/lib64 -lstdc++`)

## Observed
| compiler | compile rc | run rc | stdout |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | `e1=0 e2=1 got=[abc]` |
| clang 23.1.7 | 0 | 0 | `e1=0 e2=1 got=[abc]` |
| ftlc 0.5.5 | 0 | 0 | `e1=0 e2=1 got=[]` |

Also in `case.cpp` (with a `FailBuf` whose failure toggles): gcc/clang keep the not-yet-transferred `XY` and a later successful emit delivers `hellozY`, ftlc prints `helloz` — `X` and `Y` are lost.

## Expected (标准依据)
ISO C++20 [syncstream.syncbuf.members]/1,3 (local: /mnt/sda3/diabloforum/cxx-2026-12-02/syncstream.syncbuf.members.html ; cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_syncbuf/emit.html):
> /1 Effects: Atomically transfers the associated output of `*this` to the stream buffer `*wrapped` ...
> /3 Postconditions: **On success**, the associated output is empty.
> /4 Returns: true if all of the following conditions hold; otherwise false: (4.1) `wrapped == nullptr` is false. (4.2) All of the characters ... were successfully transferred. (4.3) ... pubsync() ... succeeded.

"On success" qualifies the empty-buffer postcondition; on failure the characters that were not transferred remain in the associated output (and nothing about the buffer may be thrown away, since the characters were never delivered). libstdc++ 16.2.0 (syncstream header) and libc++ both keep the unwritten remainder on failure, so a retry delivers `abc`.

## Got
ftlc clears the buffer unconditionally: `src/rt/prelude/streambuf.hpp:56` in `basic_syncbuf::emit()` ends with
```cpp
    __t.clear(), __flush = false;
    return ok;
```
regardless of `ok`. The buffered characters are destroyed on a failed transfer, so a later retry emits nothing.

## Dedup
See `dedup-search.txt`: local 1274-issue snapshot + live GitHub search: #827 (custom-allocator manipulators) and #828 (failbit vs badbit on osyncstream::emit failure) are related but NOT this defect. No duplicate found → candidate new issue.
