# 12-memory-garbage-collection-support — Garbage collection support — ftlc-unsupported

**Feature**: Garbage collection support  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/gc/declare_reachable.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
utility/bitset test、exit/atexit、memory（allocator / auto_ptr / owner_equal / allocation_result / GC / new）+ locale + numeric_limits；本页属于 `memory`（Garbage collection support）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/gc/declare_reachable.html`
- 清单 `../features.tsv`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
`case.cpp` 覆盖该成员的最小穿透性用法与边界检查（见源码与 `result.txt`）。

- gcc   cc=0 run=0 stdout md5=30961050fa01
- clang cc=0 run=0 stdout md5=30961050fa01
- ftlc  cc=1 run=n/a stdout md5=-
- same_out=false


## 判定
**Verdict: ftlc-unsupported** — gcc/clang cc=0，ftlc cc=1（lib-097/12-memory-garbage-collection-support/case.cpp:5:5: err）= known #1238（GC 库支持 std::declare_reachable 缺失，不重报）

详见 `case.cpp` / `cmd.txt` / `result.txt`。
