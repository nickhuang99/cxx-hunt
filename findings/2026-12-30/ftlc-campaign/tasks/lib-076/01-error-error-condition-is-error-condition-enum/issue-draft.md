# issue-draft — ftlc does not find the ADL make_error_condition(Enum) overload when constructing std::error_condition from an is_error_condition_enum type

status: NEW candidate (HP 复核后再提; worker 不自行提 issue)

feature: std::is_error_condition_enum (lib-076/01-error-error-condition-is-error-condition-enum)

version: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8; flags -std=c++11 -O0

## repro_min.cpp
```cpp
// minimal repro: ADL lookup of make_error_condition(Enum) for is_error_condition_enum specialization
#include <system_error>
#include <cstdio>
enum class MyCond { fail = 1 };
namespace std { template<> struct is_error_condition_enum<MyCond> : true_type {}; }
static inline std::error_condition make_error_condition(MyCond) { return std::error_condition(1, std::generic_category()); }
int main(){ std::error_condition c = MyCond::fail; std::printf("%d\n", c.value()); return 0; }
```

## standard basis
ISO C++11 [syserr.errcat.objects] 19.5.2.1 + [syserr.errcode.constructors]/[syserr.errcondition.constructors] (template <class ErrorConditionEnum, ...> error_condition(ErrorConditionEnum e) calls make_error_condition(e) unqualified -> ADL); cppreference `error/error_condition/is_error_condition_enum.html` example.

## dedup
q=repo:rysana-os/ftlc make_error_condition -> 0 hits
q=repo:rysana-os/ftlc error_condition -> 0 hits
q=repo:rysana-os/ftlc is_error_condition_enum -> 0 hits
q=repo:rysana-os/ftlc ADL -> (checked via make_error_condition / error_condition 0)

## observed
| compiler | cc | run | md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | a0c5a315462a |
| clang 23.1.7 | 0 | 0 | a0c5a315462a |
| ftlc 0.5.5 | 1 | n/a | - |
