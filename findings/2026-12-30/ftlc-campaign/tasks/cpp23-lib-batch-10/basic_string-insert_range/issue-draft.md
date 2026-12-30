# Issue draft — ftlc accepts `basic_string::insert_range(int, range)` and aborts at runtime (out_of_range: __pos > size)

**状态**: 草稿（HP 复核后才提）。**查重**: dedup-search.txt — GitHub/local 1274 issues: no duplicate.
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8. gcc 16.2.0 / clang 23.1.7 reject the code.
**类别**: std library / `<string>` — insert_range position check (P1206R7).

### repro_min.cpp (= neg.cpp in this dir)
```cpp
#include <string>
#include <vector>
int main(){
  std::string s = "a";
  std::vector<char> v{'b'};
  s.insert_range(0, v);   // 0 is not a const_iterator; gcc/clang reject at compile time
  return 0;
}
```

**Expected** (gcc 16.2.0 / clang 23.1.7): cc=1 — `insert_range` takes `const_iterator pos`, there is no integer-position overload ([string.insert] / P1206R7).
**Got** (ftlc 0.5.5): cc=0, then at run time SIGABRT (rc=-6) with
```
terminate called after throwing an instance of 'std::out_of_range'
  what():  basic_string::replace: __pos (which is 18446603341866369768) > this->size() (which is 1)
```
**Root cause (read from ftlc source)**: `Parser::string_method` / `string_member_kind` accept any first argument for `insert_range`; the runtime member `insert_range(const C* at, R&& r)` (`src/rt/prelude/alloc_containers.hpp:1693-1697`) computes `at - data()` from a pointer derived from the integer 0, i.e. a garbage unsigned `pos`, so the call compiles and aborts instead of being rejected by overload resolution.
