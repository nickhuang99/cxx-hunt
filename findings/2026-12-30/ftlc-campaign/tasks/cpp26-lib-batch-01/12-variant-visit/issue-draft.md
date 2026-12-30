# issue-draft · 12-variant-visit — ftlc 0.5.5: std::variant::visit (member) accepts a visitor returning different types per alternative (dup of #998?)

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: accepts-ill-formed (likely duplicate of open #998 section 2)
**Status**: DRAFT for HP review (HP reproduces before filing)

## Minimal repro (`min_visit_mixed_return.cpp`)
```cpp
#include <variant>
#include <type_traits>
int main(){
  std::variant<int, double> v = 1;
  return (int)v.visit([](auto x){
    if constexpr (std::is_same_v<decltype(x), int>) return 1;
    else return 2.0;
  });
}
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min_visit_mixed_return.cpp -o out` (gcc: `g++ -std=c++26 -O0`; clang: `clang-23 -std=c++26 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
- **gcc 16.2.0**: gcc 16.2.0 and clang 23.1.7 both cc=1: "std::visit requires the visitor to have the same return type for all alternatives".
- **ftlc 0.5.5**: ftlc 0.5.5 cc=0 run_rc=1 (accepts std::variant<int,double>::visit with int/double return).

## Expected (标准依据)
ISO C++26 [variant.visit]/5: for member visit without explicit R, every selected invocation must have the same type and value category.

## Dedup
See `dedup-search.txt` in this folder.
