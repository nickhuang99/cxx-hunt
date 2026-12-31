**Version**: ftlc 0.5.8 / 0.5.9 / 0.5.10 (x64-linux official)
**Flags**: `-std=c++23 -O0`

### Summary
Inside a template that does `using std::fabs;`, an unqualified `fabs(x)` where `x` has a class type in its own namespace (with a matching `fabs(T)` there) picks `std::fabs(double)` through the user-defined conversion `operator double()` instead of the ADL-found exact match `a::b::fabs(T)`, and the program fails with `cannot convert 'fabs(x)' from 'double' to the return type 'a::b::T'`. Per [basic.lookup.argdep] the ADL overload set is added to the ordinary lookup set, and an exact match on a non-template beats a user-defined conversion. gcc 16.2.0 and clang 22.1.8 accept.

### Minimal repro (4 lines)
```cpp
#include <cmath>
namespace a { namespace b { struct T { operator double() const; }; T fabs(T); } }
template<class X> X g(X x){ using std::fabs; return fabs(x); }
int main(){ a::b::T t; auto r = g(t); (void)r; }
```
- ftlc 0.5.10: rc=1 `error: cannot convert 'fabs(x)' from 'double' to the return type 'a::b::T'` (0.5.8/0.5.9 same)
- gcc 16.2.0: rc=0
- clang 22.1.8: rc=0

### Real-world hit
Boost.Math 1.88 `boost::math::concepts::real_concept` has `operator double()`-like conversions and its own `inline real_concept fabs(real_concept)` (real_concept.hpp:218); `boost/math/tools/roots.hpp:380` does `using std::fabs; fabs(...)`. 7 `test_instances/real_concept_test_instances_*.cpp` files fail with `cannot convert 'boost::math::concepts::real_concept' to 'double'`, plus 2 with `cannot convert 'T' to 'double'` (spherical_harmonic.hpp:40, ellint_rj.hpp:161).

### Duplicate check
Open #1782 is "next to an own overload of fabs, sqrt or sin, a call with an integer is ambiguous or takes the wrong function" — a global overload plus an integer argument; different setup. #1786 is exp10 across two files. Not a duplicate.

### Compiler Explorer
https://godbolt.org/z/4nobcjxPr
