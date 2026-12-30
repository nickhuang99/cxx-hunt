# Issue draft (candidate — HP must reproduce before filing)

**Title**: C++23 P2693R1: std::formatter<std::thread::id> accepts ill-formed format specs ({:d}, {:s}, {:x})

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: -std=c++23 -O0 (FTLC_NOCACHE=1); see cmd.txt
**Page**: cppreference `en/cpp/thread/thread/id/formatter.html` / P2693R1 [thread.id.fmt]

## Minimal repro
```cpp
#include <format>
#include <thread>
#include <sstream>
#include <string>
#include <cstdio>
int main(){
  std::thread::id id{};
  std::ostringstream os; os << id;
  std::string a = std::format("{}", id);
  std::string b = std::format("{:>20}", id);
  std::string d = std::format("{:d}", id);
  printf("eq_lt=%d w20=%zu d=%zu\n", (int)(a == os.str()), b.size(), d.size()); }
```

## Observed (result.txt)
```
# 15-thread-id-formatter -- three-way results
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

-- case.cpp
compile: gcc_cc=1 clang_cc=1 ftlc_cc=0
gcc   cc=1 err='/home/nick/workspace/01a2c6a1-68cf-72e1-b55f-188f1cd5d835/findings/2026-12-30/ftlc-campaign/tasks/lib-014/15-thread-id-formatter/case.cpp:11:31: error: call to consteval function \'std::basic_format_string<char, std::thread::id&>("{:d}")\' is'
clang cc=1 err="/home/nick/workspace/01a2c6a1-68cf-72e1-b55f-188f1cd5d835/findings/2026-12-30/ftlc-campaign/tasks/lib-014/15-thread-id-formatter/case.cpp:11:31: error: call to consteval function 'std::basic_format_string<char, std::thread::id &>::basic_for"
run ftlc  rc=0 md5=02949dff954f out='eq_lt=1 w20=36 d=36\n'

verdict=DIFF
```

## Expected
gcc 16.2.0 and clang 23.1.7 reject the program: the format string `{:d}` is not valid for `std::formatter<std::thread::id>` (only fill-and-align and width are permitted, [thread.id.fmt]/1).
ftlc 0.5.5 accepts it (cc=0) and prints the default thread::id representation.

## Why
std::formatter<std::thread::id> only supports fill-and-align and width ([thread.id.fmt] / P2693R1); ftlc accepts {:d}, {:s}, {:x} and prints the default representation, while gcc 16.2.0 and clang 23.1.7 fail the consteval format-string check. ftlc does reject the truly malformed "{" and the generic {:d} on std::string, so the hole is specific to the thread::id formatter parse.

## Dedup
dedup-search.txt -> no duplicate found (live GitHub search 2026-12-30 + 1274-issue local snapshot).
