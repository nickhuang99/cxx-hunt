# std::apply (P0229R1) — 三方实测（C++17）

## 判定
**支持**

## 为什么引入（[why]）
C++17 前拿 tuple 调函数要手写 `index_sequence` 展开；P0229R1 把 tuple-like 拆成实参调用，是 `make_from_tuple` 的姊妹。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/apply.html`

## 用例
- `case.cpp`（md5 `1474767438e1` 三方一致）：tuple / pair / `std::array` 三种 tuple-like、空 tuple 调无参 lambda、**成员函数指针** `std::apply(&Obj::sum, tuple<Obj&,int,int>)`、`std::tie` 传引用回写（`a=11 s=x!`）、非 const 引用 tuple 内改值（`t=14,16`）、被调函数抛异常穿透 `caught=42`。

## 环境与复现
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- stdout 全文见 `result.txt`，逐命令见 `cmd.txt`；复现：`python3 ../run_batch.py <feature-id>`

