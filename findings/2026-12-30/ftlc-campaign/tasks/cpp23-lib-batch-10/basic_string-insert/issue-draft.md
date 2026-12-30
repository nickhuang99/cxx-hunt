# Issue draft — ftlc accepts non-existent `basic_string::insert(const_iterator, const basic_string&)` (and `vector::insert(int, value)` segfaults)

**状态**: 草稿（HP 复核后才提）。**查重**: dedup-search.txt — GitHub/local 1274 issues: no duplicate.
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8. gcc 16.2.0 / clang 23.1.7 reject the code.
**类别**: std library / `<string>` — missing overload check in `string_method("insert")`.

### repro_min.cpp
```cpp
#include <string>
#include <cstdio>
int main(){
  std::string s = "ab", t = "XY";
  s.insert(s.begin(), t);   // no such overload in C++23: insert(iterator, string)
  std::printf("%s\n", s.c_str());
}
```

**Expected** (gcc 16.2.0: `no matching function for call to 'std::__cxx11::basic_string<char>::insert(std::__cxx11::basic_string<char>::iterator, std::string&)'`; clang 23.1.7: `no matching member function for call to 'insert'`): cc=1. C++23 [string.insert] overloads (1)-(11) never include `insert(const_iterator, const basic_string&)` or `insert(const_iterator, StringViewLike)`.
**Got** (ftlc 0.5.5): cc=0, run_rc=0, stdout `XYab` — the call is accepted and behaves like `insert(0, str)` (the iterator argument is coerced to a position).
**Related probe** (same class of bug, `vector`): `std::vector<int> v{1}; v.insert(0, 2);` → ftlc cc=0, run_rc=139 (SIGSEGV); gcc/clang cc=1.
**Root cause (read from ftlc source)**: `Parser::string_method` (`src/front/sema_library.cpp:786+`) handles `insert` by argument-shape heuristics (`string_member_kind` lines 765-783) and does not verify that the first argument of an iterator-position form is actually an iterator; `string_arg` converts the `std::string` argument to string for the 2-arg shape.
