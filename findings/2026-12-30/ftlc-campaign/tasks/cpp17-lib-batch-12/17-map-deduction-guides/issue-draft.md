# issue-draft — std::map 4-argument deduction guide missing (group D: 17)

## status
SAME ROOT AS #1369 (open, "C++17: 4-argument deduction guide (InputIt, InputIt, Comp, Alloc) missing for set/multiset/multimap CTAD"). #1369 body does not include std::map; do NOT open a new issue — HP can append a std::map repro to #1369.

## Repro (17-map-deduction-guides/repro_min.cpp)
```cpp
#include <map>
#include <vector>
#include <string>
#include <functional>
#include <memory>
int main(){
    using P = std::pair<int, std::string>;
    using CP = std::pair<const int, std::string>;
    std::vector<P> v{{1, "a"}, {2, "b"}};
    std::map m(v.begin(), v.end(), std::greater<int>(), std::allocator<CP>());
    return (int)m.size();
}
```
| compiler | cc | note |
|---|---|---|
| gcc 16.2.0 | 0 | run 输出 2 |
| clang 23.1.7 (gcc16 headers) | 0 | run 输出 2 |
| **ftlc 0.5.5** | 1 | 推断 `std::map<std::pair<int,string>*, ...>`，`no matching member function for call to operator()(std::pair<int,std::string>*, std::pair<int,std::string>* const)` |

## Standard basis
cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/deduction_guides.html guide (1): `template<class InputIt, class Comp = less<...>, class Alloc = allocator<...>> map(InputIt, InputIt, Comp = Comp(), Alloc = Alloc()) -> map<...>`. ftlc source `map_set.hpp:1514-1545` `__FTL_ASSOC_GUIDES` lacks the 4-parameter `M(It, It, C, A)` form (same as #1369's set/multiset/multimap).
