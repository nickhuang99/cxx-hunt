# issue-draft — std::allocation_result

状态：**NOT a new issue** — version-gate family #1365/#1371/#1373/#1413-1416。
版本：ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8)。flags: `-std=c++11 -O0`。

## repro_min.cpp
```cpp
#include <memory>
int main(){ std::allocation_result<int*> r; r.ptr = nullptr; r.count = 0; return r.count; }
```

## 实测（-std=c++11 -O0，三方）
- gcc   cc=1 run=None lib-097/10-memory-allocation-result-allocation-result/repro_mi
- clang cc=1 run=None lib-097/10-memory-allocation-result-allocation-result/repro_mi
- ftlc  cc=0 run=0 

## 版本门证据（-std=c++23 下同一 repro）
- gcc   cc=0 run=0 
- clang cc=0 run=0 
- ftlc  cc=0 run=0 

## 依据
cppreference memory/allocation_result; ISO C++23 [allocator.uses] / P0401R6；本实体 since C++23，在 -std=c++11 下三方规范应拒绝（gcc/clang cc=1），ftlc 接受（cc=0 并运行）。

查重见 `dedup-search.txt`。
