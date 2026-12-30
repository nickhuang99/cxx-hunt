# issue-draft — std::function_ref

状态：**NOT a new issue** — version-gate family #1365/#1371/#1373/#1413-1416。
版本：ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8)。flags: `-std=c++11 -O0`。

## repro_min.cpp
```cpp
#include <functional>
int sq(int x){return x*x;}
int main(){ std::function_ref<int(int)> r = sq; return r(3) == 9 ? 0 : 1; }
```

## 实测（-std=c++11 -O0，三方）
- gcc   cc=1 run=None lib-096/18-utility-functional-function-ref-function-ref/repro_
- clang cc=1 run=None lib-096/18-utility-functional-function-ref-function-ref/repro_
- ftlc  cc=0 run=0 

## 版本门证据（-std=c++26 下同一 repro）
- gcc   cc=0 run=0 
- clang cc=0 run=0 
- ftlc  cc=0 run=0 

## 依据
cppreference utility/functional/function_ref (P0792R14 C++26, library Fundamentals TS); ISO C++26 [func.func.ref]；本实体 since C++26，在 -std=c++11 下三方规范应拒绝（gcc/clang cc=1），ftlc 接受（cc=0 并运行）。

查重见 `dedup-search.txt`。
