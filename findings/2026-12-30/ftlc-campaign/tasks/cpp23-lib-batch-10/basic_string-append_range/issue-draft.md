# Issue draft — std::basic_string<wchar_t/u16string/u32string> lacks the C++23 range members (append_range/assign_range/insert_range/replace_with_range)

**状态**: 草稿（HP 复核后才提）。**查重**: dedup-search.txt — GitHub search 0 duplicate, local 1274-issue snapshot 0 duplicate.
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8. gcc 16.2.0 / clang 23.1.7 (gcc16 headers) accept the code.
**类别**: std library / `<string>` — C++23 P1206R7 container-compatible-range on `basic_string<CharT>` for CharT != char.

### repro_min.cpp (in this dir)
```cpp
#include <string>
#include <string_view>
#include <cstdio>
int main(){
  std::wstring w = L"ab";
  w.append_range(std::wstring_view(L"XY"));
  std::printf("%zu\n", w.size());
}
```

**Expected** (gcc 16.2.0, clang 23.1.7): cc=0, run_rc=0, stdout `4` (md5 48a24b70a0b376535542b996af517398).
**Got** (ftlc 0.5.5): cc=1
```
basic_string-append_range/repro_min.cpp:6:5: error: no member function named 'append_range' in 'std::ba
```

**Root cause (read from ftlc source)**: the range members are implemented only on the char `__ftl_astring` hook (`src/rt/prelude/alloc_containers.hpp:1685-1701`: `append_range`, `assign_range`, `insert_range`, `replace_with_range`), and the frontend only routes `string_method` for `Type::is_string()` i.e. `std_string` (char `basic_string`) — `src/front/types.cpp:207-214` marks only the char `string_type`. For `std::basic_string<wchar_t>` the class has no user-visible member and `sema_overload.cpp:4405` reports `no member function named 'append_range' in 'std::basic_string<wchar_t>'`.

**Measured matrix (ftlc cc / gcc cc / clang cc)**:
| call | ftlc | gcc16 | clang23 |
|---|---|---|---|
| `w.append_range(wstring_view)` | 1 | 0 | 0 |
| `w.assign_range(wstring_view)` | 1 | 0 | 0 |
| `w.insert_range(w.begin()+1, wstring_view)` | 1 | 0 | 0 |
| `w.replace_with_range(w.begin(), w.begin()+1, wstring_view)` | 1 | 0 | 0 |
| `u16string.append_range(u16string_view)` | 1 | 0 | 0 |
| `u32string.append_range(u32string_view)` | 1 | 0 | 0 |
| `w.contains(L'b') / w.ends_with(L"cd")` (non-range, control) | 0 | 0 | 0 |

**Also in this slug's case.cpp**: passing `std::ranges::subrange` to `std::string::append_range` fails with `no matching function: the argument has no implicit conversion to a string` — same root cause as the separate subrange issue-draft (sema_library.cpp:203-207).
