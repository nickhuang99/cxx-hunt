# P0137R1 — std::launder（CWG 1776：含引用成员对象的替换）

## 判定
**支持**

## 为什么引入（[why]）
C++17 的对象模型收紧（基于 P0137R1）后，安置 new 在同一存储上创建新对象时，旧指针若带 const 成员/引用成员/基类子对象，未必能透明地指向新对象（[basic.life]/8）；`std::launder` 显式取得指向新对象的指针（<new>）。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/launder.html`。

## 用例（case.cpp）
- `struct X { const int n; }`：同址 placement-new 覆盖，旧指针 `p->n` 与新指针 `q->n`，`std::launder(&q->n)`；
- **CWG 1776 类**：`struct Ref { int& r; }` 在同一存储上析构后重建，`std::launder(rq)->r` 指向新引用对象；
- 基类子对象：`Derived/Base` placement-new 覆盖，`std::launder(reinterpret_cast<Derived*>(buf))`；
- 非对象指针上 launder 恒等（`&arr[2]` 值保持、地址相等）；
- 补充探针（三方一致）：`#include <launder>` 三方都报 file not found（标准要求 std::launder 在 `<new>`，无独立头）；`std::launder(p)==p`、`sizeof(std::launder(p))==sizeof(Obj*)`。

## 实测（-std=c++17 -O0）
| 编译器 | cc/run | stdout md5 |
|---|---|---|
| gcc 16.2.0 | 0/0 | 88529b97ad9e |
| clang 23.1.7 | 0/0 | 88529b97ad9e |
| ftlc 0.5.5 | 0/0 | 88529b97ad9e |

stdout：`2 2\n2\n10\n20\n0 0\n2 1\n`
（注：placement-new 覆盖 const 成员/引用成员是**未定义行为**边界上的标准用例场景；用例按 cppreference 的 launder 典型例编写，三方一致。）
FTM：`__cpp_lib_launder` 三方 201606L。
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- 复现：`python3 ../run_batch.py <feature-id>`（逐命令见 cmd.txt）
