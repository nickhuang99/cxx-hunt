# issue-draft · 14-assoc-hetero-overloads — ftlc 0.5.5: associative containers lack P2363R5 heterogeneous try_emplace / insert_or_assign / insert overloads

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: missing C++26 feature / rejects-valid
**Status**: DRAFT for HP review (HP reproduces before filing)

## Minimal repro (`min_hetero_try_emplace.cpp`)
```cpp
#include <map>
#include <string>
#include <string_view>
int main(){ std::map<std::string, int, std::less<>> m; m.try_emplace(std::string_view("c"), 3); }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min_hetero_try_emplace.cpp -o out` (gcc: `g++ -std=c++26 -O0`; clang: `clang-23 -std=c++26 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
- **gcc 16.2.0**: gcc 16.2.0 cc=0 run=0: m.try_emplace(std::string_view("c"), 3) and m.insert_or_assign(std::string_view("a"), 9) on std::map<std::string,int,std::less<>> work.
- **ftlc 0.5.5**: ftlc 0.5.5 cc=1: "no matching member function for call to 'try_emplace(std::string_view, int)'" (and insert_or_assign(std::string_view, int)); __cpp_lib_associative_heterogeneous_insertion undefined.

## Expected (标准依据)
ISO C++26 [associative.map.overview] / P2363R5: template<class K> try_emplace(K&& k, Args&&... args) for associative containers that have a transparent comparator (and matching insert/insert_or_assign overloads).

## Dedup
See `dedup-search.txt` in this folder.
