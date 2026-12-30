# issue-draft · 06-chrono-hash — ftlc 0.5.5: std::hash has no specialization for std::chrono::sys_days / duration (P2592R3)

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: missing C++26 feature / rejects-valid
**Status**: DRAFT for HP review (HP reproduces before filing)

## Minimal repro (`min_chrono_hash.cpp`)
```cpp
#include <chrono>
#include <functional>
int main(){ using namespace std::chrono; std::hash<sys_days>{}(sys_days{year{2026}/12/30}); }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min_chrono_hash.cpp -o out` (gcc: `g++ -std=c++26 -O0`; clang: `clang-23 -std=c++26 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
- **gcc 16.2.0**: gcc 16.2.0 cc=0 run=0 ("d=1 dur=1 tp=1 ty=1").
- **ftlc 0.5.5**: ftlc 0.5.5 cc=1: "std::hash has no specialization for 'std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<long, std::ratio<86400, 1>>>'".

## Expected (标准依据)
ISO C++26 [time.hash] / P2592R3: template<> struct hash<chrono-type> for duration, time_point and calendar types.

## Dedup
See `dedup-search.txt` in this folder.
